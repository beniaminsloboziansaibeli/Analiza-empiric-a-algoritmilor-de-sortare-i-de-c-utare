from util_beniamin import este_prim, factorial, salveaza_prime

nume = input("Introdu numele tău: ").strip()
numar = int(input("Introdu un număr: "))

if este_prim(numar):
    print(f"Numărul {numar} este prim! 🔥")
else:
    print(f"Numărul {numar} nu este prim.")

fact = factorial(numar)
if fact is not None:
    print(f"Factorialul lui {numar} este {fact}.")
else:
    print("Nu se poate calcula factorialul pentru numere negative.")

nume_fisier = f"prime_{nume}.txt"
salveaza_prime(numar, nume_fisier)
print(f"Toate numerele prime până la {numar} au fost salvate în fișierul '{nume_fisier}'. ")
print("Ești bravo 😊")
