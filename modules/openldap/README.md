# OpenLDAP

## License files in the overlay

Upstream states the licenses behind each overlay `LICENSE.<component>` only in
source comments, and `license(text = ...)` takes a file. Each is the lines cited
on its `license` target, with comment markers and trailing whitespace removed.
They are committed rather than extracted at build time so that the text stays
the text its `kind` was classified from. Other `license` targets read files
from the archive.

A notice can also be attached to sources that carry it reworded or in part.

Nothing compares a `LICENSE.<component>`, its cited lines or its `kind` with
upstream, so a release that moves or edits a notice still builds unchanged.
