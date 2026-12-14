#include <string.h>
#include <yaml.h>

int main(void) {
  static const char doc[] = "a: [1, 2, {b: c}]\n";
  yaml_parser_t parser;
  yaml_event_t event;
  int scalars = 0;
  int done = 0;
  if (!yaml_parser_initialize(&parser)) return 2;
  yaml_parser_set_input_string(&parser, (const unsigned char *)doc, strlen(doc));
  while (!done) {
    if (!yaml_parser_parse(&parser, &event)) {
      yaml_parser_delete(&parser);
      return 3;
    }
    if (event.type == YAML_SCALAR_EVENT) scalars++;
    done = event.type == YAML_STREAM_END_EVENT;
    yaml_event_delete(&event);
  }
  yaml_parser_delete(&parser);
  return scalars == 5 ? 0 : 1;
}
