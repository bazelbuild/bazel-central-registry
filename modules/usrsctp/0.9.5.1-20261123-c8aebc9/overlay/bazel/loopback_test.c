// Connects two in-process SCTP sockets over AF_CONN and sends data both ways.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <usrsctp.h>

#define CHECK(condition)                                               \
  do {                                                                 \
    if (!(condition)) {                                                \
      fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition);  \
      exit(1);                                                         \
    }                                                                  \
  } while (0)

enum { kPort = 5001, kLargeMessage = 100000, kMaxSteps = 1000 };

struct packet {
  struct packet *next;
  void *to;
  size_t length;
  unsigned char data[1];
};

// usrsctp passes an association's peer address to send_packet and takes it as both addresses in
// usrsctp_conninput, so each end uses its own handle for itself and for its peer.
static int client_end, server_end;
static struct packet *head, **tail = &head;

// Queued, not delivered: usrsctp may hold locks here.
static int send_packet(void *from, void *buffer, size_t length, uint8_t tos,
                       uint8_t set_df) {
  struct packet *packet = malloc(sizeof(*packet) + length);
  (void)tos;
  (void)set_df;
  CHECK(packet != NULL);
  packet->next = NULL;
  packet->to = from == &client_end ? &server_end : &client_end;
  packet->length = length;
  memcpy(packet->data, buffer, length);
  *tail = packet;
  tail = &packet->next;
  return 0;
}

static void step(void) {
  while (head != NULL) {
    struct packet *packet = head;
    head = packet->next;
    if (head == NULL) tail = &head;
    usrsctp_conninput(packet->to, packet->data, packet->length, 0);
    free(packet);
  }
  usrsctp_handle_timers(10);
}

static void debug_printf(const char *format, ...) {
  va_list args;
  va_start(args, format);
  vfprintf(stderr, format, args);
  va_end(args);
}

static struct sockaddr_conn address(void *end) {
  struct sockaddr_conn result;
  memset(&result, 0, sizeof(result));
#ifdef __APPLE__
  result.sconn_len = sizeof(result);
#endif
  result.sconn_family = AF_CONN;
  result.sconn_port = htons(kPort);
  result.sconn_addr = end;
  return result;
}

static struct socket *bound_socket(void *end) {
  struct sockaddr_conn local = address(end);
  struct socket *sock =
      usrsctp_socket(AF_CONN, SOCK_STREAM, IPPROTO_SCTP, NULL, NULL, 0, NULL);
  CHECK(sock != NULL);
  CHECK(usrsctp_set_non_blocking(sock, 1) == 0);
  CHECK(usrsctp_bind(sock, (struct sockaddr *)&local, sizeof(local)) == 0);
  return sock;
}

static void transfer(struct socket *from, struct socket *to, size_t length) {
  char *sent = malloc(length), *received = malloc(length);
  size_t offset = 0;
  int i, flags = 0;
  CHECK(sent != NULL && received != NULL);
  for (offset = 0; offset < length; ++offset) sent[offset] = (char)(offset % 251);
  CHECK(usrsctp_sendv(from, sent, length, NULL, 0, NULL, 0, SCTP_SENDV_NOINFO,
                      0) == (ssize_t)length);
  offset = 0;
  for (i = 0; i < kMaxSteps && !(flags & MSG_EOR); ++i) {
    ssize_t n;
    step();
    do {
      socklen_t info_length = 0;
      unsigned int info_type = 0;
      flags = 0;
      n = usrsctp_recvv(to, received + offset, length - offset, NULL, NULL,
                        NULL, &info_length, &info_type, &flags);
      if (n > 0) offset += (size_t)n;
    } while (n > 0 && offset < length && !(flags & MSG_EOR));
  }
  CHECK(flags & MSG_EOR);
  CHECK(offset == length);
  CHECK(memcmp(sent, received, length) == 0);
  free(sent);
  free(received);
}

int main(void) {
  struct sockaddr_conn remote = address(&client_end);
  struct socket *listener, *client, *server = NULL;
  int i;

  usrsctp_init_nothreads(0, send_packet, debug_printf);
  usrsctp_register_address(&client_end);
  usrsctp_register_address(&server_end);

  listener = bound_socket(&server_end);
  CHECK(usrsctp_listen(listener, 1) == 0);
  client = bound_socket(&client_end);
  // Returns EINPROGRESS; the accept below is the check.
  (void)usrsctp_connect(client, (struct sockaddr *)&remote, sizeof(remote));
  for (i = 0; i < kMaxSteps && server == NULL; ++i) {
    step();
    server = usrsctp_accept(listener, NULL, NULL);
  }
  CHECK(server != NULL);
  CHECK(usrsctp_set_non_blocking(server, 1) == 0);

  transfer(client, server, 5);
  transfer(server, client, 5);
  transfer(client, server, kLargeMessage);

  usrsctp_close(client);
  usrsctp_close(server);
  usrsctp_close(listener);
  for (i = 0; i < kMaxSteps && usrsctp_finish() != 0; ++i) step();
  CHECK(i < kMaxSteps);
  while (head != NULL) {
    struct packet *packet = head;
    head = packet->next;
    free(packet);
  }
  return 0;
}
