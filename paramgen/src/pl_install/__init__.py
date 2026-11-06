"""Installing a ParamGen package on a machine, and removing it again.

Nothing in the editor or the generator depends on this package: it is only
used by ``bin/run_install.py``, which "Install ParamGen.exe" starts, and by
the Settings > Apps entry that uninstalls.  See ``install.py`` for what an
install does, and ``paramgen/packaging/README.md`` for how a package is made.
"""
