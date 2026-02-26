from collections import Counter

"""
stats.py
Input format:
  line 1: n
  line 2: n integers separated by spaces

Paradigm: Object-Oriented (StatisticsCalculator class)
"""

class StatisticsCalculator:
    def __init__(self, numbers):
        # Store the list inside the object (encapsulation)
        if not numbers:
            raise ValueError("List cannot be empty.")
        self.numbers = numbers

    def mean(self):
        """Mean = sum / count"""
        return sum(self.numbers) / len(self.numbers)

    def median(self):
        """
        Median:
        - Sort list (does not change original)
        - If odd length: middle value
        - If even length: average of two middle values
        """
        s = sorted(self.numbers)
        n = len(s)
        mid = n // 2
        if n % 2 == 1:
            return float(s[mid])
        return (s[mid - 1] + s[mid]) / 2

    def mode(self):
        """
        Mode:
        - Count frequencies using Counter (dictionary-like)
        - Return ONE mode
        - If multiple modes tie, return the smallest one
        """
        counts = Counter(self.numbers)
        max_freq = max(counts.values())
        modes = [k for k, v in counts.items() if v == max_freq]
        return min(modes)

def main():
    # Read input
    n = int(input().strip())
    nums = list(map(int, input().split()))

    # Validate count
    if len(nums) != n:
        print("Invalid input count.")
        return

    # Create object and compute results
    calc = StatisticsCalculator(nums)

    print(f"Mean: {calc.mean():.2f}")
    print(f"Median: {calc.median():.2f}")
    print(f"Mode: {calc.mode()}")

if __name__ == "__main__":
    main()