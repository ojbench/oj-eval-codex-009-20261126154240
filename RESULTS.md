# Validation and Submission

- Implemented contiguous storage with explicit object lifetimes, geometric growth,
  deep copying, checked access, and mutable/const iterators in `src/vector.hpp`.
- Push-back is amortized O(1); insertion and erasure are O(n); storage is O(n).
- All seven supplied drivers matched their expected output with GCC C++14 at O2.
- `tests/regression.cpp` passed AddressSanitizer and UndefinedBehaviorSanitizer,
  including randomized comparisons, aliasing, object lifetimes, and copy failures.
- Repaired the submission client's missing `submit_code` method.
- Submitted source revision: `296f0ac0170f43f6e0f063892e6cd3979c93d79d`.
- ACMOJ problem: 2579.
- Submission ID: **879388**.
- Final result: **Accepted**, score **140**, all 14 groups passed.
- Attempts used: **1 of 4**.

The source was committed and its remote hash verified before submission. No
repository modifications or pushes occurred while the judge was evaluating it.
