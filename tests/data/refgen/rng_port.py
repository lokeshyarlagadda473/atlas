"""Independent Python port of the generators Atlas uses (for reference data).

SplitMix64 and xoshiro256** are the published algorithms (Steele/Lea/Flood
2014; Blackman & Vigna 2018). Atlas's seeding, uniform_below and
uniform_double conventions are re-implemented here from the C++ headers'
documented behaviour so that the C++ and Python results can be compared.
"""

MASK = (1 << 64) - 1


def splitmix64(state):
    """Yields the SplitMix64 output stream for a given 64-bit seed."""
    while True:
        state = (state + 0x9E3779B97F4A7C15) & MASK
        z = state
        z = ((z ^ (z >> 30)) * 0xBF58476D1CE4E5B9) & MASK
        z = ((z ^ (z >> 27)) * 0x94D049BB133111EB) & MASK
        yield z ^ (z >> 31)


def rotl(x, k):
    return ((x << k) | (x >> (64 - k))) & MASK


class Xoshiro256StarStar:
    def __init__(self, state):
        self.s = list(state)

    @classmethod
    def from_seed(cls, seed):
        sm = splitmix64(seed)
        return cls([next(sm) for _ in range(4)])

    def next(self):
        s = self.s
        result = (rotl((s[1] * 5) & MASK, 7) * 9) & MASK
        t = (s[1] << 17) & MASK
        s[2] ^= s[0]
        s[3] ^= s[1]
        s[1] ^= s[2]
        s[0] ^= s[3]
        s[2] ^= t
        s[3] = rotl(s[3], 45)
        return result

    def uniform_double(self):
        return (self.next() >> 11) * 2.0 ** -53

    def uniform_below(self, bound):
        threshold = ((1 << 64) - bound) % bound  # 2^64 mod bound
        while True:
            r = self.next()
            if r >= threshold:
                return r % bound


if __name__ == "__main__":
    # Published test vectors (rand_xoshiro crate test suite).
    sm = splitmix64(1234567)
    got = [next(sm) for _ in range(5)]
    want = [6457827717110365317, 3203168211198807973, 9817491932198370423,
            4593380528125082431, 16408922859458223821]
    print("splitmix64(1234567):", "MATCH" if got == want else f"MISMATCH {got}")
    x = Xoshiro256StarStar([1, 2, 3, 4])
    got = [x.next() for _ in range(10)]
    want = [11520, 0, 1509978240, 1215971899390074240, 1216172134540287360,
            607988272756665600, 16172922978634559625, 8476171486693032832,
            10595114339597558777, 2904607092377533576]
    print("xoshiro256**([1,2,3,4]):", "MATCH" if got == want else f"MISMATCH {got}")
