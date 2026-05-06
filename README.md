# Alumni Connect

A C++ Qt desktop application that helps BMCC students discover and connect with relevant alumni mentors based on shared majors, interests, career goals, and target schools.

> **CSC 211 Honors Project** — Spring 2026
> **Project Maker:** Ziyang Zhang
> **Project Instructor:** Dr. Mohammad Azhar

---

## Inspiration

At BMCC, students often spend their first year navigating the school without a clear sense of direction. By the time most of us reach our second year and start looking for alumni who can share real-world experience, we've already taken classes that don't fully align with our goals — and missed out on the kind of guidance that goes beyond a syllabus.

A major isn't just the courses you take. It's the outside activities you join, the side projects you build, and the skills you teach yourself in your free time. Alumni who've already walked the path know which of those things actually matter. But there's no easy way for a student to find the right alumni and ask.

Alumni Connect is a small attempt to fix that — a single, focused tool that pairs students with alumni mentors based on the things they actually have in common.

## Project Description

Alumni Connect is a single-window desktop application built with C++ and the Qt framework. It runs locally on macOS and provides three core flows:

- **Students** register their academic and career profile (name, major, interests, career goal, target transfer school) and receive a list of the top 3 most relevant alumni mentors.
- **Alumni** register their professional profile (name, major, company, job title, school, description) so they're discoverable by future students.
- **Anyone** can browse the full alumni directory and view individual profiles.

The app is built around a clean multi-page design using `QStackedWidget`, where each page has one clear purpose. All alumni data persists to disk in a plain-text file (`alumni.txt`), so registrations from previous sessions are automatically loaded on startup.

## Algorithm

The matching engine assigns each alumnus a relevance score based on the current student's profile, then returns the three highest-scoring matches.

Scoring rules (`computeMatchScore` in `mainwindow.cpp`):

| Condition | Points |
|---|---|
| Student's major matches alumnus's major (case-insensitive substring match) | +3 |
| Student's interest appears in alumnus's major or job title | +2 |
| Student's target transfer school matches alumnus's school | +2 |
| Student's career goal appears in alumnus's job title or description | +1 |

After scoring, alumni are sorted in descending order of score and the top 3 are displayed on the match result page along with their full profile details and match score, so the student can see *why* each mentor was suggested.

## Technical Architecture

**Languages and tools:**
- C++17
- Qt 6.11 (Widgets, Designer, QtCreator)
- CMake build system

**Class hierarchy:**
- `Person` (base class) — common fields: `name`, `major`
- `Alumni : public Person` — adds `company`, `jobTitle`, `description`, `alumniSchool`
- `Student : public Person` — adds `interest`, `careerGoal`, `targetTransferCollege`

**Required C++ concepts demonstrated:**
- **Vector** — `std::vector<Alumni>` stores the alumni database in memory
- **Classes** — `Person`, `Alumni`, `Student` with const-correct getters and setters
- **Inheritance** — `Alumni` and `Student` inherit publicly from `Person`
- **Aggregation** — `MainWindow` aggregates `vector<Alumni>` and the current `Student` and `Alumni` instances
- **Input validation** — empty-field checks and pipe-character rejection on form submission
- **File I/O** — `QFile` + `QTextStream` for reading/writing pipe-delimited records to `alumni.txt`
- **Exception handling** — `try`/`catch` blocks around file I/O with `std::runtime_error` thrown for malformed data, missing files, or write failures
- **Templates** — `trimmed<StringT>` is a function template that strips whitespace from any string-like type, used to clean every form field before storing or saving

## Challenges

**Object name mismatches between Designer and code.** Qt's auto-connect mechanism requires the slot name to match the widget's `objectName` exactly — `on_<objectName>_clicked()`. Early in the project, buttons would silently fail to do anything because the code referenced `pushButton_view_alumni` while Designer still had the default name `pushButton_2`. Tracking these down meant carefully cross-checking every widget in the Object Inspector against every slot in the code. Eventually I developed a habit of renaming every widget in Designer the moment I dropped it on the page.

**File I/O with proper exception handling.** Persisting alumni data to disk was the riskiest part of the project. The first version of `loadAlumniFromFile()` would crash the app on a missing or malformed file. I had to think carefully about the three real failure modes — file not present (normal first launch, fall back to seed data), file unreadable (throw and warn the user), file corrupt at a specific line (throw with the line number for debugging). Wrapping each case in a meaningful `try`/`catch` instead of a generic catch-all forced me to actually understand what could go wrong.

**Learning Qt as a first-time user.** Most of my prior C++ experience was console-based. Qt's signal/slot model, the Designer-to-code workflow, the way QSS stylesheets cascade across widget types, and how the build system links `.ui` files into the compiled binary were all new to me. A surprising amount of project time went into reading documentation, experimenting with widget hierarchies, and understanding why a global `QLabel { color: ... }` rule didn't apply to `QListWidget` items.

## Accomplishments and What I Learned

- Built a complete multi-page desktop application from scratch, end-to-end
- Designed a class hierarchy with proper inheritance and learned when to use it (and when not to)
- Implemented a real recommendation algorithm that produces explainable results
- Made data persistence work reliably across application restarts
- Wrote exception handling that's actually useful, not decorative
- Got comfortable enough with Qt to design custom UIs, write QSS, and debug the auto-connect mechanism
- Learned to use Git and GitHub to manage a real project (this is my first GitHub repository)

The biggest takeaway is something the syllabus can't teach: how much of a real software project is making thoughtful design decisions, not just writing code. Choosing pipe-delimited over CSV, choosing `applicationDirPath()` over `AppDataLocation`, choosing to overwrite the entire file on every save instead of appending — none of these are obvious from a textbook, and each one shaped how robust the final app turned out to be.

## Future Direction

Features I plan to add or explore beyond this semester:

- **Student preferences** — let students filter mentors by preferred industry (Tech, Finance, Healthcare, Creative, etc.) before matching, so the algorithm weights their stated preferences
- **Rating system** — allow students to rate alumni after a mentorship session so highly-rated mentors are surfaced first to future students
- **Networking layer** — replace the local file with a real client-server architecture so the alumni database is shared across all users (this was the original "networking" topic from my proposal)
- **Authentication** — replace the current "registration" form with real login + password so users can return to their own profile
- **Richer profiles** — graduation year, available mentoring time, contact preferences, photo
- **Better matching algorithm** — beyond keyword overlap; possibly a small ML model trained on past student-alumni pairings

## Build and Run

**Requirements:** Qt 6.11+, CMake 3.16+, a C++17 compiler.

```bash
git clone https://github.com/anthonyoungprograme/alumni-connect.git
cd alumni-connect
# Open CMakeLists.txt in Qt Creator, configure for your kit, then Build & Run.
```

The app creates `alumni.txt` next to the executable on first run.

## Acknowledgments

Project guidance: Dr. Mohammad Azhar, BMCC CSC 211 Honors.

Built as a final honors project, Spring 2026.
