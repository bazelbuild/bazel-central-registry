/* Only exports glib's own symbols. The zlib, libffi and pcre2 linked into the shared libraries stay
 * private, so they can't conflict with other copies in the same program. */
{
  global:
    g_*;
    glib_*;
    __glib_*;
  local:
    *;
};
