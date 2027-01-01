"""Check that a netlist does not name where the build ran.

Yosys puts the name of every file it reads into the netlist. A file of the
share directory must go by `+/<path>`, not by the path it was opened with.

Expected environment variables (set via Bazel env/rlocationpath):
  NETLIST - rlocation path to a JSON netlist mapped with `techmap`
"""

import os
import re
import sys

from python.runfiles import runfiles


def main() -> None:
    r = runfiles.Create()

    with open(r.Rlocation(os.environ["NETLIST"]), encoding="utf-8") as f:
        netlist = f.read()

    # `src` is a `|` separated list of `<file>:<position>`.
    if not re.search(r'["|]\+/techmap\.v:', netlist):
        sys.exit("The netlist does not name +/techmap.v.")

    # Generated names hold file names too, so look at the whole text.
    for needle in ("bazel-out", ".runfiles", "/share/"):
        if needle in netlist:
            sys.exit(f"The netlist names where the share directory is: {needle}")

    absolute = sorted(set(re.findall(r'["|](/[^"|:]*):', netlist)))
    if absolute:
        sys.exit("Absolute paths in the netlist:\n  " + "\n  ".join(absolute))

if __name__ == "__main__":
    main()
