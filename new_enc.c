/* encrypt.c
   Slightly stronger XOR-based encryptor (still simple)
   Per byte:
     1) x ^= k
     2) x = x + index
     3) x ^= rotl(k, key_rot)
     4) x = rotl(x, data_rot)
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

    printf("File to encrypt: ");
    if (scanf("%255s", inPath) != 1) return 1;
    printf("Encrypted output file: ");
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
        uint8_t byte = (uint8_t)ch;

        uint8_t k = (uint8_t)key[index % keyLen];

        /* step 1: XOR with key byte */
        uint8_t x = byte ^ k;

        /* step 2: add index (wrap at 256) */
        x = (uint8_t)((x + (index & 0xFF)) & 0xFF);

        /* step 3: XOR with rotated key variant (rotation depends on index mod 3) */
        unsigned key_rot = (unsigned)((index % 3) + 1); /* 1..3 */
        uint8_t krot = rotl8(k, key_rot);
        x = x ^ krot;

        /* step 4: rotate data left by (index % 5)+1 (1..5) */
        unsigned data_rot = (unsigned)((index % 5) + 1);
        x = rotl8(x, data_rot);

        fputc((int)x, out);
        index++;
    }

    fclose(in);
    fclose(out);
    printf("Encryption complete: %s\n", outPath);
    return 0;
}
