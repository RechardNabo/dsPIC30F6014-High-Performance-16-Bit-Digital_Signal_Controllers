class MockDspicAccumulator:
    def __init__(self):
        self.accumulator = 0

    def mac(self, samples, coefficients):
        if len(samples) != len(coefficients):
            raise ValueError("sample/coefficient length mismatch")
        self.accumulator += sum(int(x) * int(c) for x, c in zip(samples, coefficients))

    def read_q15(self):
        rounded = self.accumulator + (16384 if self.accumulator >= 0 else -16384)
        return max(-32768, min(32767, rounded >> 15))

    def clear(self):
        self.accumulator = 0
