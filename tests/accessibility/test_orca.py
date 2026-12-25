"""Small end-to-end check that Orca presents plugin accessibility events."""

from __future__ import annotations

import importlib.util
import json
import os
from pathlib import Path
import secrets
import shutil
import subprocess
import sys
import time

import gi
import pytest

gi.require_version("Atspi", "2.0")
gi.require_version("Gdk", "3.0")
from gi.repository import Atspi, GLib  # noqa: E402
from gi.repository import Gdk  # noqa: E402


XK_UP = 0xFF52
XK_RIGHT = 0xFF53
XK_DOWN = 0xFF54
XK_SPACE = 0x0020
XK_END = 0xFF57
XK_SHIFT_L = 0xFFE1


def synthesize_physical_key(keysym: int) -> None:
    """Send a real X11 press/release pair through the application's focus path."""
    found, entries = Gdk.Keymap.get_default().get_entries_for_keyval(keysym)
    assert found and entries, f"No keycode for keysym {keysym:#x}"
    keycode = entries[0].keycode
    assert Atspi.generate_keyboard_event(keycode, None, Atspi.KeySynthType.PRESS)
    time.sleep(0.15)
    assert Atspi.generate_keyboard_event(keycode, None, Atspi.KeySynthType.RELEASE)


def synthesize_physical_chord(modifier: int, keysym: int) -> None:
    """Send a modifier+key chord through the same X11 path."""
    def keycode_for(value: int) -> int:
        found, entries = Gdk.Keymap.get_default().get_entries_for_keyval(value)
        assert found and entries, f"No keycode for keysym {value:#x}"
        return entries[0].keycode

    modifier_code = keycode_for(modifier)
    key_code = keycode_for(keysym)
    assert Atspi.generate_keyboard_event(modifier_code, None, Atspi.KeySynthType.PRESS)
    assert Atspi.generate_keyboard_event(key_code, None, Atspi.KeySynthType.PRESS)
    time.sleep(0.15)
    assert Atspi.generate_keyboard_event(key_code, None, Atspi.KeySynthType.RELEASE)
    assert Atspi.generate_keyboard_event(modifier_code, None, Atspi.KeySynthType.RELEASE)


def type_physical_text(value: str) -> None:
    for character in value:
        if character == "\n":
            synthesize_physical_key(0xFF0D)
        elif character.isupper():
            synthesize_physical_chord(XK_SHIFT_L, ord(character.lower()))
        else:
            synthesize_physical_key(ord(character))


def wait_for_application(pid: int) -> Atspi.Accessible:
    deadline = time.monotonic() + 15
    while time.monotonic() < deadline:
        try:
            desktop = Atspi.get_desktop(0)
            for index in range(desktop.get_child_count()):
                application = desktop.get_child_at_index(index)
                if application.get_process_id() == pid:
                    return application
        except GLib.GError:
            pass
        time.sleep(0.05)
    raise TimeoutError("RmlUi accessibility example did not register with AT-SPI")


def walk(root: Atspi.Accessible):
    yield root
    for index in range(root.get_child_count()):
        yield from walk(root.get_child_at_index(index))


def wait_for(predicate, timeout: float = 10) -> None:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        context = GLib.MainContext.default()
        while context.pending():
            context.iteration(False)
        try:
            if predicate():
                return
        except GLib.GError:
            pass
        time.sleep(0.05)
    raise TimeoutError("The accessibility state did not reach the expected value")


def find_node(root: Atspi.Accessible, role: Atspi.Role, name: str) -> Atspi.Accessible:
    matches = [
        node for node in walk(root)
        if node.get_role() == role and node.get_name() == name
    ]
    assert len(matches) == 1, (
        f"Expected one {role.value_name} named {name!r}, found {len(matches)}"
    )
    return matches[0]


def wait_for_orca(process: subprocess.Popen[bytes]) -> None:
    deadline = time.monotonic() + 30
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise RuntimeError(f"Orca exited early with status {process.returncode}")
        result = subprocess.run(
            [
                "gdbus", "call", "--session",
                "--dest", "org.gnome.Orca1.Service",
                "--object-path", "/org/gnome/Orca1/Service",
                "--method", "org.gnome.Orca1.Service.GetVersion",
            ],
            capture_output=True,
            check=False,
        )
        if result.returncode == 0:
            return
        time.sleep(0.05)
    raise TimeoutError("Orca did not expose its remote-control service")


def speech_records(log_path: Path) -> list[dict]:
    if not log_path.exists():
        return []
    return [json.loads(line) for line in log_path.read_text().splitlines()]


def wait_for_speech(log_path: Path, expected: str, after: int = 0) -> None:
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        records = speech_records(log_path)[after:]
        if any(record.get("kind") == "speech" and expected in record.get("text", "")
               for record in records):
            return
        time.sleep(0.05)
    records = speech_records(log_path)[after:]
    raise TimeoutError(f"Orca did not speak {expected!r}; new records: {records!r}")


def test_orca_presents_accessibility_updates(tmp_path: Path) -> None:
    if shutil.which("orca") is None:
        pytest.skip("Orca is not installed")
    if importlib.util.find_spec("orca") is None:
        pytest.skip("The installed Orca does not expose its Python modules")

    app = subprocess.Popen([os.environ["RMLUI_ACCESSIBILITY_TEST_BINARY"]])
    orca: subprocess.Popen[bytes] | None = None
    try:
        application = wait_for_application(app.pid)

        environment = os.environ.copy()
        for variable, directory in (
            ("HOME", "home"),
            ("XDG_DATA_HOME", "data"),
            ("XDG_CONFIG_HOME", "config"),
            ("XDG_CACHE_HOME", "cache"),
            ("XDG_STATE_HOME", "state"),
        ):
            path = tmp_path / directory
            path.mkdir()
            environment[variable] = str(path)
        environment.update({
            "BRLAPI_HOST": "127.0.0.1:9999",
            "GDK_BACKEND": "x11",
            "GSETTINGS_BACKEND": "memory",
            "ORCA_TEST_RPC_SECRET": secrets.token_hex(32),
            "ORCA_TEST_SPEECH_SERVER_FACTORY": "orca_dummy_speech",
        })

        # Start Orca's main module directly. Its CLI rejects any second Orca
        # process globally, even though this one is isolated on a private bus.
        orca = subprocess.Popen(
            [sys.executable, str(Path(__file__).with_name("orca_test_runner.py"))],
            env=environment,
        )
        wait_for_orca(orca)

        speech_log = tmp_path / "speech.jsonl"
        result = subprocess.run(
            [
                "gdbus", "call", "--session",
                "--dest", "org.gnome.Orca1.Service",
                "--object-path", "/org/gnome/Orca1/Service/SpeechPresenter",
                "--method", "org.gnome.Orca1.SpeechPresenter.SetLogFileForTesting",
                environment["ORCA_TEST_RPC_SECRET"], str(speech_log),
            ],
            capture_output=True,
            text=True,
            check=False,
        )
        assert result.returncode == 0, result.stderr

        button = next(
            node for node in walk(application)
            if node.get_role() == Atspi.Role.PUSH_BUTTON
            and node.get_name() == "Direct announcement"
        )
        assert Atspi.Action.do_action(button, 0)
        wait_for_speech(speech_log, "Direct game announcement")

        heading = find_node(application, Atspi.Role.HEADING, "Hello world")
        speech_start = len(speech_records(speech_log))
        assert Atspi.Component.grab_focus(heading)
        wait_for(lambda: heading.get_state_set().contains(Atspi.StateType.FOCUSED))
        wait_for_speech(speech_log, "Hello world", speech_start)

        notes = next(
            node for node in walk(application)
            if node.get_role() == Atspi.Role.ENTRY and node.get_name() == "Notes"
        )
        speech_start = len(speech_records(speech_log))
        assert Atspi.Component.grab_focus(notes)
        wait_for(lambda: notes.get_state_set().contains(Atspi.StateType.FOCUSED))
        wait_for_speech(speech_log, "Notes", speech_start)
        type_physical_text("this\nis\na\ntest")
        wait_for(lambda: Atspi.Text.get_text(notes, 0, -1) == "this\nis\na\ntest")
        wait_for(lambda: Atspi.Text.get_caret_offset(notes) == 14)
        speech_start = len(speech_records(speech_log))
        synthesize_physical_key(XK_UP)
        wait_for(lambda: (
            Atspi.Text.get_caret_offset(notes) == 9
            and Atspi.Text.get_string_at_offset(
                notes, Atspi.Text.get_caret_offset(notes), Atspi.TextGranularity.LINE
            ).content == "a\n"
        ))
        wait_for_speech(speech_log, "a", speech_start)
        speech_start = len(speech_records(speech_log))
        synthesize_physical_key(XK_DOWN)
        wait_for(lambda: Atspi.Text.get_caret_offset(notes) == 11)
        wait_for_speech(speech_log, "test", speech_start)
        synthesize_physical_chord(XK_SHIFT_L, XK_END)
        wait_for(lambda: (
            Atspi.Text.get_selection(notes, 0).start_offset == 11
            and Atspi.Text.get_selection(notes, 0).end_offset == 14
        ))
        assert Atspi.Text.set_caret_offset(notes, 14)
        wait_for(lambda: (
            Atspi.Text.get_caret_offset(notes) == 14
            and Atspi.Text.get_n_selections(notes) == 0
        ))
        synthesize_physical_key(XK_UP)
        wait_for(lambda: Atspi.Text.get_caret_offset(notes) == 9)
        synthesize_physical_key(XK_DOWN)
        wait_for(lambda: Atspi.Text.get_caret_offset(notes) == 11)

        difficulty = find_node(application, Atspi.Role.COMBO_BOX, "Difficulty")
        assert Atspi.Component.grab_focus(difficulty)
        wait_for(lambda: difficulty.get_state_set().contains(Atspi.StateType.FOCUSED))

        speech_start = len(speech_records(speech_log))
        assert Atspi.Action.do_action(difficulty, 0)
        wait_for(lambda: any(
            node.get_role() == Atspi.Role.MENU_ITEM
            and node.get_name() == "Normal"
            for node in walk(application)
        ))
        normal = find_node(application, Atspi.Role.MENU_ITEM, "Normal")
        wait_for(lambda: normal.get_state_set().contains(Atspi.StateType.FOCUSED))
        wait_for_speech(speech_log, "Normal", speech_start)

        speech_start = len(speech_records(speech_log))
        assert Atspi.generate_keyboard_event(XK_DOWN, None, Atspi.KeySynthType.SYM)
        wait_for_speech(speech_log, "Hard", speech_start)
        hard = find_node(application, Atspi.Role.MENU_ITEM, "Hard")
        wait_for(lambda: hard.get_state_set().contains(Atspi.StateType.FOCUSED))
        assert Atspi.Action.do_action(hard, 0)
        wait_for(lambda: not any(
            node.get_role() == Atspi.Role.MENU
            for node in walk(application)
        ))

        assert Atspi.Action.do_action(difficulty, 0)
        wait_for(lambda: (
            find_node(application, Atspi.Role.MENU_ITEM, "Hard")
            .get_state_set().contains(Atspi.StateType.FOCUSED)
        ))

        assert Atspi.generate_keyboard_event(XK_UP, None, Atspi.KeySynthType.SYM)
        # The tree/focus update is deterministic; Orca may legitimately emit
        # only an interrupt when moving back to an already-presented item.
        wait_for(lambda: (
            find_node(application, Atspi.Role.MENU_ITEM, "Normal")
            .get_state_set().contains(Atspi.StateType.FOCUSED)
        ))

        master_volume = find_node(
            application, Atspi.Role.SLIDER, "Master volume"
        )
        speech_start = len(speech_records(speech_log))
        assert Atspi.Component.grab_focus(master_volume)
        wait_for(
            lambda: master_volume.get_state_set().contains(Atspi.StateType.FOCUSED)
        )
        wait_for_speech(speech_log, "Master volume", speech_start)
        wait_for_speech(speech_log, "40", speech_start)

        speech_start = len(speech_records(speech_log))
        assert Atspi.Value.set_current_value(master_volume, 70)
        wait_for(
            lambda: Atspi.Value.get_current_value(master_volume) == pytest.approx(70)
        )
        wait_for_speech(speech_log, "70", speech_start)

        speech_start = len(speech_records(speech_log))
        assert Atspi.generate_keyboard_event(XK_RIGHT, None, Atspi.KeySynthType.SYM)
        wait_for(
            lambda: Atspi.Value.get_current_value(master_volume) == pytest.approx(80)
        )
        wait_for_speech(speech_log, "80", speech_start)

        loading_progress = find_node(
            application, Atspi.Role.PROGRESS_BAR, "Loading progress"
        )
        advance_progress = find_node(
            application, Atspi.Role.PUSH_BUTTON, "Advance loading"
        )
        speech_start = len(speech_records(speech_log))
        assert Atspi.Action.do_action(advance_progress, 0)
        wait_for(
            lambda: Atspi.Value.get_current_value(loading_progress)
            == pytest.approx(50)
        )
        wait_for_speech(speech_log, "50", speech_start)

        stereo = find_node(application, Atspi.Role.RADIO_BUTTON, "Stereo")
        speech_start = len(speech_records(speech_log))
        assert Atspi.Component.grab_focus(stereo)
        wait_for(lambda: stereo.get_state_set().contains(Atspi.StateType.FOCUSED))
        wait_for_speech(speech_log, "Stereo", speech_start)
        wait_for_speech(speech_log, "Audio output", speech_start)

        headphones = find_node(
            application, Atspi.Role.RADIO_BUTTON, "Headphones"
        )
        speech_start = len(speech_records(speech_log))
        assert Atspi.Component.grab_focus(headphones)
        wait_for(
            lambda: headphones.get_state_set().contains(Atspi.StateType.FOCUSED)
        )
        wait_for_speech(speech_log, "Headphones", speech_start)
        wait_for_speech(speech_log, "not selected", speech_start)

        speech_start = len(speech_records(speech_log))
        assert Atspi.generate_keyboard_event(XK_SPACE, None, Atspi.KeySynthType.SYM)
        wait_for(
            lambda: headphones.get_state_set().contains(Atspi.StateType.CHECKED)
        )
        wait_for_speech(speech_log, "selected", speech_start)
    finally:
        for process in (orca, app):
            if process is not None and process.poll() is None:
                process.terminate()
                try:
                    process.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    process.kill()
                    process.wait()
