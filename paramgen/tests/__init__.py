"""Self-test fixtures for the generator and editor."""

import atexit
import os
import shutil
import tempfile
from pathlib import Path


def use_temporary_app_state() -> None:
    """Give this suite and the commands it starts a fresh copy of the shipped choices."""
    state = tempfile.TemporaryDirectory(prefix="paramgen_test_state_")
    atexit.register(state.cleanup)
    template = Path(__file__).resolve().parents[1] / "templates" / "choices.json"
    shutil.copyfile(template, Path(state.name) / "choices.json")
    os.environ["PARAMGEN_STATE_DIR"] = state.name
