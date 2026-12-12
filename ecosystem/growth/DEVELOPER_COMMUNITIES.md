# Developer communities

These are public communities only. Read each community's rules before posting, because most forbid pure self-promotion. Every post must be useful to someone who never installs Atlas. A trusted adult reviews posts before they go out.

| # | Community | Audience | What it accepts | What Atlas brings | Timing |
|---|---|---|---|---|---|
| 1 | r/cpp | Experienced C++ developers | Technical articles and discussions; self-promotion only with substance | "We replaced mutex deques with Chase–Lev deques: profile, failures, results" (article 2) | After article 2 is on the site |
| 2 | r/cpp_questions | Learners | Questions and answers | Answer concurrency questions; link Atlas only where it directly answers | Ongoing, 2 answers/week |
| 3 | r/Cplusplus | General C++ | Projects and articles | The project introduction (article 1) | After v0.2.0 |
| 4 | isocpp.org "Suggest an Article" (isocpp.org/blog/suggest) | Very broad C++ readership | High-quality articles; editors decide | Articles 2 and 3 | After each is published |
| 5 | Lobsters (lobste.rs) | Systems programmers | Invite-only; links to technical writing | Article 2 or 3, posted by an existing member who finds it interesting | Only if someone with an account wants to share it |
| 6 | Hacker News (Show HN) | Broad technical audience | Show HN: something people can try | A demo application plus v0.2.0, with honest benchmarks | **Only after** v0.2.0, ≥10 activated evaluators and a working demo |
| 7 | Stack Overflow | Problem-solvers | Answers, not promotion | Answers about deterministic parallel reductions and work stealing | Ongoing |
| 8 | GitHub topics `cpp`, `hpc`, `parallel-computing`, `work-stealing` | Browsers | Topic tags on the repo | Already tagged; a clear README matters most | Done |
| 9 | C++ community Discords (e.g. the #include<C++> server) | Mixed | Per-server rules; usually a projects channel | Ask for design feedback in the appropriate channel | After v0.2.0 |
| 10 | Better Scientific Software (bssw.io) | Research software engineers | Blog articles submitted as GitHub pull requests; editorial review | Article 3 (what reproducibility means) and article 11 | January 2027 |
| 11 | US-RSE (us-rse.org; Slack is its main platform; about 4,000 members) | RSEs in the US | Community Slack; newsletter | Ask a question in the relevant channel; offer an evaluation | After joining (an adult helps with the account) |
| 12 | Society of Research Software Engineering (UK) | RSEs in the UK and Europe | Slack and events | Same as US-RSE | January 2027 |
| 13 | C++ Stories (cppstories.com) | Intermediate C++ | Guest posts at the editor's discretion | Article 5 (thread pool in modern C++) | Pitch after 3 articles exist |
| 14 | Meeting C++ / CppCon / C++Now | Conference audiences | Calls for talks, usually in spring | A talk on the scheduler story, or a lightning talk | Watch for 2027 calls (Meeting C++ 2026's call closed in June) |
| 15 | HPC Carpentry and Software Carpentry communities | Instructors and learners | Lesson contributions | A short lesson on parallel reductions | Spring 2027 |

## Discussion starters (each links to Atlas only as "one implementation you can read")

1. How should a C++20 runtime make parallel reductions deterministic, and what does that cost?
2. Work stealing vs. a central queue: when does the simple one win?
3. How do you measure task-startup overhead without measuring your benchmark harness?
4. Can reproducibility and parallel speed coexist? Where does the reduction order come from?
5. What makes a C++ parallel library easy to adopt: CMake, vcpkg, headers, docs?

## Things not to do

- Post the same link to several communities on the same day.
- Ask for stars, or ask friends to upvote. Vote manipulation breaks every platform's rules and destroys credibility.
- Post benchmarks without the machine and the limitations.
