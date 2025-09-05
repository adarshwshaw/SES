#ifndef SES_H
#define SES_H

int b64_encode(const char *in, int in_len, char *out, int *out_len);
int b64_decode(const char *in, int in_len, char *out, int *out_len);

#endif