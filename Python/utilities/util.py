# Colored text using RGB codes
def rgb_text(text, r, g, b):
    return f"\033[38;2;{r};{g};{b}m{text}\033[0m"

# Checks if integer n is a prime number
def checkPrime(n):
    if n <= 1:
        return False
    if n <= 3:
        return True
    if n % 2 == 0 or n % 3 == 0:
        return False
    limit = math.isqrt(n)
    for i in range(5, limit + 1, 6):
        if n % i == 0 or n % (i + 2) == 0:
            return False       
    return True

# error messages 
def invalid(arg):
    messages = {
        "ValueError": "Invalid value",
        "TypeError": "Invalid variable type",
        "UnicodeDecodeError": "Invalid character decoding",
        "UnicodeEncodeError": "Invalid character encoding",
        "IndexError": "Invalid index",
        "AttributeError": "Invalid attribute",
        "NameError": "Invalid name",
        "SyntaxError": "Invalid syntax",
        "KeyError": "Invalid key",
        "RuntimeError": "Runtime error",
        "ZeroDivisionError": "Cannot divide by zero",
        "OverflowError": "Numeric overflow",
        "StopIteration": "Iterator exhausted",
        "OSError": "Operating system error",
    }

    if isinstance(arg, BaseException):
        name = arg.__class__.__name__
        detail = f" ({arg})" if str(arg) else ""
    else:
        name = str(arg)
        detail = ""

    message = messages.get(name, f"Caught a {name}")
    print(f"{message}. Please try again. {detail}.")

