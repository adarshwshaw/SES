#include "ses.h"

static char b64_table[64] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// 3 plain text char = 4 encoded chars

int b64_encode(const char *in, int in_len, char *out, int *out_len) {
  *out_len = (in_len + 2) / 3 * 4;
  int i = 0, j = 0;
  while (i < in_len) {
    int octet_a = (i < in_len) ? in[i++] : 0;
    int octet_b = (i < in_len) ? in[i++] : 0;
    int octet_c = (i < in_len) ? in[i++] : 0;

    int triple = (octet_a << 16) | (octet_b << 8) | octet_c;

    for (int k = 3; k >= 0; k--) {
      int pos = (triple >> (k * 6)) & 0x3f;
      out[j++] = b64_table[pos];
    }
    if (j > *out_len)
      return -1;
  }

  if (in_len % 3 == 1) {
    out[--j] = '=';
    out[--j] = '=';
    j += 2;
  } else if (in_len % 3 == 2) {
    out[--j] = '=';
    j++;
  }
  return !(j == (*out_len));
}

static int b64_decodeChar(char c) {
  if (c == '=')
    return 0;
  for (int i = 0; i < 64; i++) {
    if (b64_table[i] == c)
      return i;
  }
  return -1;
}
int b64_decode(const char *in, int in_len, char *out, int *out_len) {
  *out_len = (in_len >> 2) * 3;
  if (in[in_len - 1] == '=')
    *out_len = *out_len - 1;
  if (in[in_len - 2] == '=')
    *out_len = *out_len - 1;

  int i = 0, j = 0;
  int sextet[4];
  while (i < in_len) {
    for (int k = 0; k < 4; k++) {
      sextet[k] = b64_decodeChar(in[i++]);
    }
    int quad =
        (sextet[0] << 18) | (sextet[1] << 12) | (sextet[2] << 6) | sextet[3];

    for (int k = 2; k >= 0; k--) {
      int pos = (quad >> (k * 8)) & 0xff;
      out[j++] = (char)pos;
    }
  }
  return 0;
}