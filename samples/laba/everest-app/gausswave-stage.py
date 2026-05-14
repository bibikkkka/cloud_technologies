import sys


def main():
    left = float(sys.argv[1])
    right = float(sys.argv[2])
    value = 0.5 * (left + right)

    with open("value.txt", "w") as output:
        output.write(str(value))


if __name__ == "__main__":
    main()
