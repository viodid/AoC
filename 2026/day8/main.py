SEED = "bdmwrvhq"
PASSWORD_START = 1514
# PASSWORD_START = 100000000001514
PASSWORD_LENGTH = 16
# SEED = "abcde"
# PASSWORD_START = 60
# PASSWORD_LENGTH = 8


def WordPass1() -> str:
    extended_seed = SEED
    offset = 0
    while len(extended_seed) < PASSWORD_START + PASSWORD_LENGTH:
        extended_seed += extended_seed[offset : offset + offset + 1][::-1]
        offset += 1

    return extended_seed[PASSWORD_START - 1 : PASSWORD_START + PASSWORD_LENGTH - 1]


if __name__ == "__main__":
    print(f"part 1: {WordPass1()}")
