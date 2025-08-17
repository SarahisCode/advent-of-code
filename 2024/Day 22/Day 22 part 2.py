from pathlib import Path
from math import floor

mod_path = Path(__file__).parent
relative_path_1 = 'Day 22 input.txt'
src_path_1 = (mod_path / relative_path_1).resolve()
with open(src_path_1, "r") as a:
    input_lines = a.readlines()


def mix(a,b):
    return a^b#bitwise xor

def prune(a):
    return a%16777216

def mune(a, b):
    return prune(mix(a,b))
all_sellers_prices = []
for line in input_lines:
    seller_prices = []
    n = int(line.strip())
    seller_prices.append(n%10)
    for _ in range(2000):
        n = mune(n, n*64)
        n = mune(n, floor(n/32))
        n = mune(n, n*2048)
        seller_prices.append(n%10)
    all_sellers_prices.append(seller_prices)
print(len(all_sellers_prices))