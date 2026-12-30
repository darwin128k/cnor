/**
 * @file
 * @brief Host-only binary envelope fixture builder; no private key handling.
 */
#include "cnor/module/image/signed/format.h"
#include "targets/qemu/module/sign/fixture.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief Write one little-endian 32-bit word.
 * @param[in,out] out Output file.
 * @param[in] value Word to encode.
 * @return true on successful write.
 */
static bool
write_word(FILE *out, uint32_t value)
{
    for (unsigned i = 0; i < sizeof(value); ++i)
    {
        if (fputc((int)(value & UINT8_MAX), out) == EOF)
        {
            return false;
        }
        value >>= CNOR_MODULE_SIGNED_BYTE_SHIFT;
    }
    return true;
}

/**
 * @brief Determine a bounded nonempty file length and rewind.
 * @param[in,out] input Open binary file.
 * @param[out] size Exact file length.
 * @return true on valid length.
 */
static bool
length(FILE *input, uint32_t *size)
{
    if (!input || fseek(input, 0, SEEK_END))
    {
        return false;
    }
    long n = ftell(input);
    if (n <= 0 || (unsigned long)n > UINT32_MAX || fseek(input, 0, SEEK_SET))
    {
        return false;
    }
    *size = (uint32_t)n;
    return true;
}

/**
 * @brief Copy a precise number of binary bytes.
 * @param[in,out] input Open source.
 * @param[in,out] output Open destination.
 * @param[in] size Exact number of bytes.
 * @return true on complete copy.
 */
static bool
copy(FILE *input, FILE *output, uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        int byte = fgetc(input);
        if (byte == EOF || fputc(byte, output) == EOF)
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief Prepare a complete authenticated message for the external signer.
 * @param[in] source Native module file path.
 * @param[in] destination Output message path.
 * @return true after writing header and complete image.
 */
static bool
prepare(const char *source, const char *destination)
{
    FILE *input = fopen(source, "rb");
    FILE *output = fopen(destination, "wb");
    uint32_t size;
    bool ok = input && output && length(input, &size) &&
              write_word(output, CNOR_MODULE_SIGNED_MAGIC) &&
              write_word(output, CNOR_MODULE_SIGNED_VERSION) &&
              write_word(output, CNOR_MODULE_SIGNED_ED25519) &&
              write_word(output, CNOR_QEMU_SIGNED_KEY_ID) && write_word(output, size) &&
              write_word(output, CNOR_MODULE_ED25519_SIGNATURE_BYTES) && copy(input, output, size);
    if (input)
    {
        ok = fclose(input) == 0 && ok;
    }
    if (output)
    {
        ok = fclose(output) == 0 && ok;
    }
    return ok;
}

/**
 * @brief Append the exact detached signature to the authenticated message.
 * @param[in] message Signed message path.
 * @param[in] signature Detached signature path.
 * @param[in] destination Complete envelope output path.
 * @return true after exact concatenation.
 */
static bool
finish(const char *message, const char *signature, const char *destination)
{
    FILE *input = fopen(message, "rb");
    FILE *sig = fopen(signature, "rb");
    FILE *output = fopen(destination, "wb");
    uint32_t size, sig_size;
    bool ok = input && sig && output && length(input, &size) && length(sig, &sig_size) &&
              sig_size == CNOR_MODULE_ED25519_SIGNATURE_BYTES && copy(input, output, size) &&
              copy(sig, output, sig_size);
    if (input)
    {
        ok = fclose(input) == 0 && ok;
    }
    if (sig)
    {
        ok = fclose(sig) == 0 && ok;
    }
    if (output)
    {
        ok = fclose(output) == 0 && ok;
    }
    return ok;
}

/**
 * @brief Extract the raw key only from the canonical Ed25519 SPKI structure.
 * @param[in] source OpenSSL-generated DER public key file path.
 * @param[in] destination Generated C initializer header path.
 * @return true for exactly one valid encoded public key.
 */
static bool
public_header(const char *source, const char *destination)
{
    /* DER SubjectPublicKeyInfo: Ed25519 OID 1.3.101.112; 32-byte BIT STRING. */
    uint8_t prefix[] = {0x30, 0x2a, 0x30, 0x05, 0x06, 0x03, 0x2b, 0x65, 0x70, 0x03, 0x21, 0};
    uint8_t actual[sizeof(prefix)], bytes[CNOR_MODULE_ED25519_KEY_BYTES];
    FILE *input = fopen(source, "rb");
    FILE *output = fopen(destination, "w");
    bool ok = input && output && fread(actual, 1, sizeof(actual), input) == sizeof(actual) &&
              !memcmp(prefix, actual, sizeof(prefix)) &&
              fread(bytes, 1, sizeof(bytes), input) == sizeof(bytes) && fgetc(input) == EOF &&
              !ferror(input);
    if (ok)
    {
        ok = fprintf(output, "/* Ephemeral smoke public key; not a production trust root. */\n"
                             "#ifndef CNOR_QEMU_SIGNED_PUBLIC_BYTES\n"
                             "#define CNOR_QEMU_SIGNED_PUBLIC_BYTES {") >= 0;
        for (size_t i = 0; i < sizeof(bytes) && ok; ++i)
        {
            ok = fprintf(output, "0x%02x%s", (unsigned)bytes[i],
                         i + 1u == sizeof(bytes) ? "" : ", ") >= 0;
        }
        ok = fprintf(output, "}\n#endif\n") >= 0 && ok;
    }
    if (input)
    {
        ok = fclose(input) == 0 && ok;
    }
    if (output)
    {
        ok = fclose(output) == 0 && ok;
    }
    return ok;
}

/**
 * @brief Run the host fixture envelope utility.
 * @param[in] argc Argument count.
 * @param[in] argv Command and path arguments.
 * @return Zero for successful generation.
 */
int
main(int argc, char **argv)
{
    bool ok = false;
    if (argc == 4 && !strcmp(argv[1], "prepare"))
    {
        ok = prepare(argv[2], argv[3]);
    }
    else if (argc == 5 && !strcmp(argv[1], "finish"))
    {
        ok = finish(argv[2], argv[3], argv[4]);
    }
    else if (argc == 4 && !strcmp(argv[1], "public"))
    {
        ok = public_header(argv[2], argv[3]);
    }
    return ok ? 0 : 1;
}
