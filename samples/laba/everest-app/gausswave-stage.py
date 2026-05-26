import sys


def read_float(path):
    with open(path, "r") as source:
        return float(source.read().strip())


def write_value(value):
    with open("value.txt", "w") as output:
        output.write(str(value))


def main():
    if len(sys.argv) >= 3:
        left = float(sys.argv[1])
        right = float(sys.argv[2])
    else:
        left = read_float("left.txt")
        right = read_float("right.txt")

    value = 0.5 * (left + right)
    write_value(value)


if __name__ == "__main__":
    main()
