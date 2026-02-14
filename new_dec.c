/* decrypt.c
   Reverse of encrypt.c:
     1) rotate right by data_rot
     2) XOR with rotated key variant
     3) subtract index
     4) XOR with key byte
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* rotate left 8-bit */
static inline uint8_t rotl8(uint8_t v, unsigned s) {
    s &= 7;
    return (uint8_t)((v << s) | (v >> (8 - s)));
}

/* rotate right 8-bit */
static inline uint8_t rotr8(uint8_t v, unsigned s) {
    s &= 7;
    return (uint8_t)((v >> s) | (v << (8 - s)));
}

int main(void) {
    char inPath[256], outPath[256], key[256];
    FILE *in = NULL, *out = NULL;

    printf("File to decrypt: ");
    if (scanf("%255s", inPath) != 1) return 1;
    printf("Decrypted output file: ");
    if (scanf("%255s", outPath) != 1) return 1;
    printf("Password/key (no spaces): ");
    if (scanf("%255s", key) != 1) return 1;

    size_t keyLen = strlen(key);
    if (keyLen == 0) {
        fprintf(stderr, "Error: key cannot be empty.\n");
        return 1;
    }

    in = fopen(inPath, "rb");
    if (!in) { perror("Error opening input file"); return 1; }
    out = fopen(outPath, "wb");
    if (!out) { perror("Error opening output file"); fclose(in); return 1; }

    int ch;
    size_t index = 0;
    while ((ch = fgetc(in)) != EOF) {
        uint8_t x = (uint8_t)ch;
        uint8_t k = (uint8_t)key[index % keyLen];

        /* reverse step 4: rotate right by data_rot */
        unsigned data_rot = (unsigned)((index % 5) + 1);
        x = rotr8(x, data_rot);

        /* reverse step 3: XOR with rotated key variant */
        unsigned key_rot = (unsigned)((index % 3) + 1); /* 1..3 */
        uint8_t krot = rotl8(k, key_rot);
        x = x ^ krot;

        /* reverse step 2: subtract index (wrap) */
        x = (uint8_t)((x - (index & 0xFF)) & 0xFF);

        /* reverse step 1: XOR with key */
        uint8_t orig = x ^ k;

        fputc((int)orig, out);
        index++;
    }

    fclose(in);
    fclose(out);
    printf("Decryption complete: %s\n", outPath);
    return 0;
}
