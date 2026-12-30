# Classroom lab: same sum, any number of threads

A 60-minute lab on why a parallel floating-point sum changes with the number of threads, and how a deterministic reduction avoids it. Students work in a browser with one notebook. It has not been used in a class yet; if you try it, please [open an issue](https://github.com/lokeshyarlagadda473/atlas/issues) and say what went wrong.

[![Open In Colab](https://colab.research.google.com/assets/colab-badge.svg)](https://colab.research.google.com/github/lokeshyarlagadda473/atlas/blob/main/examples/notebooks/same_sum_any_threads.ipynb)

The notebook file is [`examples/notebooks/same_sum_any_threads.ipynb`](https://github.com/lokeshyarlagadda473/atlas/blob/main/examples/notebooks/same_sum_any_threads.ipynb).

## Learning goals

After the lab, students can:

1. show with an example that floating-point addition is not associative;
2. explain why a sum with one chunk per thread depends on the number of threads;
3. state the two rules that make a parallel sum reproducible, and use them in code;
4. tell the difference between a *reproducible* result and an *accurate* one, and say where the guarantee stops.

## Prerequisites

- **Students:** basic Python (loops, functions, lists). They should know that a computer stores decimals with limited precision. No C++, NumPy or parallel programming experience is needed.
- **Equipment:** one computer per student or pair, with a browser, internet access and a Google account for Colab. Without Colab, use Jupyter on Linux or macOS with Git and a C++20 compiler.

## Plan

| Minutes | Step | Notebook section |
|---|---|---|
| 0–5 | [Start the install](#0-to-5-min-start-the-install) | Set-up |
| 5–15 | [Rounding by hand](#5-to-15-min-rounding-by-hand) | on paper |
| 15–27 | [Break the sum](#15-to-27-min-break-the-sum) | 1 |
| 27–39 | [Fix the sum](#27-to-39-min-fix-the-sum) | 2 |
| 39–47 | [Use a real parallel library](#39-to-47-min-use-a-real-parallel-library) | 3 |
| 47–55 | [Find the limits](#47-to-55-min-find-the-limits) | 4 |
| 55–60 | [Exit question](#55-to-60-min-exit-question) | on paper |

Answers are [at the end](#expected-answers).

### 0 to 5 min: Start the install

Open the notebook, choose **File > Save a copy in Drive**, and run the install cell. It compiles Atlas from source, which takes a while. Leave it running and go on with the next step on paper.

### 5 to 15 min: Rounding by hand

Near `1e16`, neighbouring `float` values are 2 apart, so `1e16 + 1` cannot be stored. It is rounded to `1e16`, and `-1e16 + 1` is rounded to `-1e16`.

Take the four numbers `1e16, 1, -1e16, 1`.

- **Q1.** What is the exact sum?
- **Q2.** What does a computer get when it adds them from left to right?
- **Q3.** Two threads each add two neighbouring numbers, then the two totals are added. What is the result now?
- **Q4.** Which law of ordinary arithmetic has failed?

### 15 to 27 min: Break the sum

Before running section 1, write down a prediction: will 1, 2, 3, 4 and 8 chunks give the same answer? Then run both cells.

- **Q5.** Which digits change, and which stay the same?
- **Q6.** The cell uses no threads. Why does it still tell us something about parallel sums?

Real threads finish in an unpredictable order. Imitate that by adding the same eight chunk totals in random orders. Run this in a new cell:

```python
import random

totals = [plain_sum(chunk) for chunk in np.array_split(x, 8)]
results = set()
for _ in range(20):
    random.shuffle(totals)
    results.add(plain_sum(np.array(totals)).hex())
print(len(results), "different results")
```

- **Q7.** The number of chunks is now fixed at 8. Why can the result still change?

### 27 to 39 min: Fix the sum

Read `fixed_pieces` in section 2 and run it.

- **Q8.** Which line makes the piece size independent of the thread count? Which line keeps the order fixed?

Now change the piece size. Run this in a new cell:

```python
for piece in (1024, 4096, 16384):
    print(piece, {fixed_pieces(x, threads, piece).hex() for threads in (1, 2, 4)})
```

- **Q9.** What happens when only the thread count changes? What happens when the piece size changes? What does this mean for someone who wants to repeat your result?

### 39 to 47 min: Use a real parallel library

Run section 3, which gives the same data to Atlas.

- **Q10.** How many different results do you see over all thread counts and runs?
- **Q11.** Atlas does not control which thread adds which piece. Why does that not matter?

If the install has not finished, use the [example output](#example-output) and run the cell later.

### 47 to 55 min: Find the limits

Run section 4. Compare your `atlas_hpc.sum` bits with a neighbour's, then run this in a new cell:

```python
print(float(ah.sum(x)).hex())
print(float(ah.sum(x[::-1])).hex())  # the same numbers in reverse order
```

- **Q12.** Is the Atlas result the closest to `math.fsum`? Should it be?
- **Q13.** Do the two lines above have to match?
- **Q14.** Your result matches your neighbour's. Does Atlas promise that?

### 55 to 60 min: Exit question

- **Q15.** A colleague says: "Our simulation gives a different total on 16 threads than on 8, so there must be a bug." Answer in two or three sentences.

## Expected answers

<details>
<summary>Show the answers</summary>

<ul>
<li><strong>Q1.</strong> 2.</li>
<li><strong>Q2.</strong> 1. The first <code>1</code> is lost, <code>1e16</code> and <code>-1e16</code> cancel, and the last <code>1</code> survives.</li>
<li><strong>Q3.</strong> 0. Both <code>1</code>s are lost: the totals are <code>1e16</code> and <code>-1e16</code>.</li>
<li><strong>Q4.</strong> The associative law. (The commutative law still holds: <code>a + b == b + a</code>.)</li>
<li><strong>Q5.</strong> Only the last few digits change. In our run the first 13 significant digits agreed for every chunk count.</li>
<li><strong>Q6.</strong> It groups the numbers exactly as a one-chunk-per-thread sum would. The grouping causes the change, not the threads themselves.</li>
<li><strong>Q7.</strong> The totals are added in a different order, so different roundings happen. The number printed varies from run to run; it is usually more than 1.</li>
<li><strong>Q8.</strong> The line that builds <code>pieces</code> uses <code>piece</code>, not <code>threads</code>. <code>pool.map</code> returns the totals in input order, and <code>plain_sum</code> adds them from left to right.</li>
<li><strong>Q9.</strong> Changing the thread count changes nothing: each line shows one value. Changing the piece size can change the last digits, and does here. The piece size is part of the input, so it must be kept fixed and reported.</li>
<li><strong>Q10.</strong> One.</li>
<li><strong>Q11.</strong> Each piece total is the same whoever computes it, and the totals are always added in the same order.</li>
<li><strong>Q12.</strong> It need not be. In our run the plain loop and NumPy were both closer. Reproducible means the same answer every time, not a better one.</li>
<li><strong>Q13.</strong> No. Reversing the data changes which numbers are added together. The guarantee is for the same input in the same order.</li>
<li><strong>Q14.</strong> No. The promise covers the same binary on the same machine. A match between two machines is common when they are similar, but it is not guaranteed.</li>
<li><strong>Q15.</strong> A good answer says that a different total is not proof of a bug, because the thread count can change the grouping and so the rounding. It adds that a tiny relative difference fits this explanation and a large one needs investigation. A deterministic reduction would remove this cause and make the comparison exact.</li>
</ul>

</details>

### Example output

From one Windows laptop (Python 3.14, NumPy 2.6.0, Atlas 0.2.0 built with GCC 14). Your digits may differ.

```
Section 1, one chunk per thread
1 chunks  -216927081.59054422     -0x1.9dc16d32e5bd0p+27
2 chunks  -216927081.59054676     -0x1.9dc16d32e5c25p+27
3 chunks  -216927081.59054828     -0x1.9dc16d32e5c58p+27
4 chunks  -216927081.59055018     -0x1.9dc16d32e5c98p+27
8 chunks  -216927081.59054434     -0x1.9dc16d32e5bd4p+27

Section 3, Atlas
1 threads  -0x1.9dc16d32e5bfcp+27
2 threads  -0x1.9dc16d32e5bfcp+27
3 threads  -0x1.9dc16d32e5bfcp+27
4 threads  -0x1.9dc16d32e5bfcp+27
8 threads  -0x1.9dc16d32e5bfcp+27
different results: 1
```

## Teacher note

- **Before class.** Run the whole notebook once on the network your students will use, and time the install cell. If it is slow, ask students to start it before the lesson. Colab may delete an idle session, and a new session needs the install again.
- **If the install fails.** Everything up to minute 39 works without Atlas. For the rest, use the example output above.
- **Common mistake 1:** "Threads make arithmetic wrong." Every answer here is a correctly performed sequence of rounded additions. Q6 addresses this.
- **Common mistake 2:** "Reproducible means accurate." Q12 addresses this.
- **Common mistake 3:** testing with whole numbers or with Python's built-in `sum`. Sums of moderate whole numbers are exact in `float`, so nothing changes. Since Python 3.12 the built-in `sum` corrects most rounding errors, which can hide the effect.
- **Short of time?** Drop the random-order cell and Q7. **Extra time?** Ask students to replace `x` with whole numbers, `rng.integers(-1000, 1000, n).astype(float)`, and explain why every chunk count now agrees.
- **Other tools.** Atlas is not the only solution. oneTBB has `parallel_deterministic_reduce`, and ReproBLAS targets results that do not depend on summation order. The guide [Same sum for any number of threads](../guides/same_sum_any_threads.md) compares them, and [Reproducibility](../reproducibility.md) states the exact Atlas guarantee.
- **C++ classes.** The [university kit](https://github.com/lokeshyarlagadda473/atlas/tree/main/research/university-kit) has a C++ version of this topic.
