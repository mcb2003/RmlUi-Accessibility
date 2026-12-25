"""Start Orca without its global same-user process check."""

import sys

# Orca's CLI imports these managers before the main module. Preserve that
# bootstrap order while bypassing only the CLI's global process-name check.
from orca import (  # noqa: F401
    debug,
    debugging_tools_manager,
    extension_loader,
    gsettings_registry,
    messages,
    screen_reader_manager,
    speech_manager,
)
from orca import orca

import orca_dummy_speech

# Orca 51 imports its test backend by this name instead of consulting
# ORCA_TEST_SPEECH_SERVER_FACTORY. Installed packages omit the test suite.
sys.modules["tests.integration_tests.harness.dummy_speech_server"] = orca_dummy_speech


raise SystemExit(orca.main())
