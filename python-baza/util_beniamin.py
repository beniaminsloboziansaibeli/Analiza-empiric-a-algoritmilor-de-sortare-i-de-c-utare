def factorial(n):
    
    if n < 0:
        raise ValueError("Factorialul nu este definit pentru numere negative.")
    if n == 0 or n == 1:
        return 1
    result = 1
    for i in range(2, n + 1):
        result *= i
    return result

def este_prim(n):
    if n <= 1:
        return False
    for i in range(2, int(n**0.5) + 1):
        if n % i == 0:
            return False
    return True

def salveaza_prime(pana_la, nume_fisier):
    with open(nume_fisier, "w") as f:
        for i in range(2, pana_la + 1):
            if este_prim(i):
                f.write(str(i) + "\n")

