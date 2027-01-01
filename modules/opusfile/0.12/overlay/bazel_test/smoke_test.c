#include <opusfile.h>

int main(void)
{
    /* Version 1, mono, pre-skip of 312, input rate of 48 kHz, mapping family 0. */
    static const unsigned char identification_packet[] = {
        'O', 'p', 'u', 's', 'H', 'e', 'a', 'd',
        1, 1, 0x38, 0x01, 0x80, 0xbb, 0, 0, 0, 0, 0,
    };
    OpusHead head;
    int error;

    if (opus_head_parse(&head, identification_packet, sizeof(identification_packet)) != 0
        || head.channel_count != 1 || head.pre_skip != 312
        || head.input_sample_rate != 48000) {
        return 1;
    }

    OggOpusFile *file = op_open_memory(identification_packet, sizeof(identification_packet), &error);
    if (file != NULL) {
        op_free(file);
        return 1;
    }

    return error == OP_ENOTFORMAT ? 0 : 1;
}
