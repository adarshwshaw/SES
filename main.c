#include "ses.h"
#include <stdio.h>
#include <string.h>


int main(void) {
  char *plaintext = "Adarsh";
  char cipher_text[16] = {0};
  int out_len;
  int res = b64_encode(plaintext, strlen(plaintext), cipher_text, &out_len);
  printf("%.*s\n", out_len, cipher_text);
  printf("res = %d\n", res);
  char decoded[16] = {0};
  res = b64_decode(cipher_text, strlen(cipher_text), decoded, &out_len);
  printf("%.*s\n", out_len, decoded);
  printf("res = %d\n", res);
  return 0;
}
