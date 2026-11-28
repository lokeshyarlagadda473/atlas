# Developer feedback report

Use this template after you have tried Atlas. Submit it as a GitHub issue with the **Evaluator report** template (it contains the same questions), or paste it into an issue. Answer what you can; "did not try" is a fine answer. Please be candid: negative findings are the most useful.

Do not include personal information you do not want to be public. Issues on a public repository are public.

---

## A. About your setup

- Operating system and version:
- Compiler and version:
- CMake and generator (Ninja, Make, Visual Studio…):
- CPU (model or at least core count):
- How you found Atlas:
- Your background (e.g. HPC, scientific computing, systems programming, student, other):
- Did anyone from the Atlas team help you during installation? (yes / no — if yes, how)

## B. Installation difficulty

1. Overall, installing and building Atlas was: **1** very hard · **2** hard · **3** acceptable · **4** easy · **5** very easy
2. Time from `git clone` to a successful build (minutes):
3. Time to a passing `ctest` run (minutes):
4. What, if anything, slowed you down?

## C. Build failures

- Did the build fail at any point? (yes / no)
- If yes: the exact command, the first error message (copy the text), and what you did about it:
- Did all tests pass? If not, which ones failed (copy the `ctest` summary):
- Did the examples run? Which ones did you run?
- Did installing and building `examples/consumer` work?

## D. Documentation clarity

1. The documentation was: **1** confusing · **2** often unclear · **3** adequate · **4** clear · **5** very clear
2. Which pages did you use?
3. Where did the documentation fail to answer a question you had?
4. Anything wrong or out of date? (page and sentence)

## E. API usability

1. Which module(s) did you use in your own code? (runtime / memory / compute / graph / profiling / backend / AtlasBench)
2. Briefly, what did your program do?
3. Using the API was: **1** very awkward · **2** awkward · **3** acceptable · **4** pleasant · **5** very pleasant
4. What was surprising, verbose, or error-prone?
5. Error messages: were they helpful when something went wrong?

## F. Performance expectations

1. Did you measure anything? If yes, what, how, and on what machine?
2. Did performance meet your expectations? (much worse / worse / as expected / better / much better / did not check)
3. Did you compare with another library (OpenMP, oneTBB, Eigen, BLAS, Kokkos, …)? Results and method, if so.

(Our own measurements, including where Atlas is slower than established libraries, are in `reports/PERFORMANCE_REPORT.md`.)

## G. Actual use cases

1. What would you use Atlas for, if anything?
2. What do you currently use for that?
3. What would Atlas need to do better than your current tool for you to switch?

## H. Missing functionality

- What did you look for and not find?
- Which missing feature matters most to you?

## I. Likelihood of continued use

1. How likely are you to use Atlas again in the next three months? **0** (not at all) … **10** (certainly):
2. Why that number?
3. Would you recommend it to a colleague in its current state? (yes / no / with caveats — which?)

## J. Contribution (optional)

- Did you open issues or pull requests? Links:
- Would you be willing to contribute? In which area?

## K. Credit

- May we list you as an evaluator in the release notes / AUTHORS.md? (no / yes, as: name or handle)

---

### For maintainers: how reports are processed

Each report gets a reply within 7 days. Concrete problems become issues labelled `evaluator-feedback` (with a link back to the report). Numeric answers are aggregated in `evaluation_summary.md` with the count of respondents for every figure; free-text answers are summarised, not cherry-picked. No report is excluded because it is negative.
