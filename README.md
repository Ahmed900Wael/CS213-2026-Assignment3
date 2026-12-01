# CS213: Object-Oriented Programming — Assignment 3 (Board Game Suite)

**Institution:** Faculty of Computing and Artificial Intelligence, Cairo University (FCAI-CU)  
**Course:** CS213 — Object-Oriented Programming (2026–2027, First Semester)  
**Instructor:** Prof. Dr. Mohammad El-Ramly  
**Sections:** S15 & S16

---

## Team Roster & ID-Ordered Game Distribution

Per Assignment 3 rules, individual games are assigned strictly by ascending Student ID order, alongside 3 shared group games:

| Student Name                                    | Student ID | Section | ID Rank        | Assigned Individual Games (Task 3)                            | Shared Group Games (Task 2)                                                                                                  |
| :---------------------------------------------- | :--------- | :------ | :------------- | :------------------------------------------------------------ | :--------------------------------------------------------------------------------------------------------------------------- |
| **Ahmed Wael Mohamed** _(Lead / Git Architect)_ | `20250073` | S15     | 1st (Smallest) | **#1** SUS<br>**#2** Four-in-a-row                            | **#9** Numerical Tic-Tac-Toe<br>**#11** Infinity Tic-Tac-Toe<br>**#13** Memory Tic-Tac-Toe _(or team selection from #9–#13)_ |
| **Eyad Waleed**                                 | `20250101` | S15     | 2nd            | **#3** 5x5 Tic-Tac-Toe<br>**#4** Word Tic-Tac-Toe (`dic.txt`) | Shared Group Implementation                                                                                                  |
| **Hamad Essam**                                 | `20250202` | S16     | 3rd            | **#5** Misère Tic-Tac-Toe<br>**#6** Diamond Tic-Tac-Toe       | Shared Group Implementation                                                                                                  |
| **Youssef Mohamed Osman**                       | `20250791` | S16     | 4th (Largest)  | **#7** 4x4 Tic-Tac-Toe<br>**#8** Pyramid Tic-Tac-Toe          | Shared Group Implementation                                                                                                  |

---

## Architecture & Design Principles

This suite extends the generic `bgf` (`BoardGame_Framework.h`) architecture using standard C++ without modifying a single line of the base framework:

1. **Open/Closed Principle (OCP):** All 11 games inherit from `bgf::Board<T>`, `bgf::Player<T>`, and `bgf::ConsoleUI<T>`, working seamlessly with `bgf::GameEngine<T>` untouched.
2. **Separation of Concerns:** Zero console I/O (`std::cin` / `std::cout`) exists inside any `Board` or AI class; all rendering and input live strictly inside `UI` classes.
3. **Modern C++ & Smart Pointers:** Uses class templates, `std::unique_ptr`, `std::shared_ptr`, `std::optional` (for piece-sliding origin coordinates in 4x4 Tic-Tac-Toe), and `<random>`.
4. **Decoupled Dual-Mode Execution:** Supports both blocking terminal gameplay (`engine.run()`) and event-driven Win32 GUI execution (`engine.submit_move()` + `engine.step_ai()`).

---

## Project Structure (Flat Root Directory)

All source files live in a single directory to comply with submission packaging rules:

```text
CS213-2026-Assignment3/
├── BoardGame_Framework.h       # Core generic framework (DO NOT MODIFY)
├── XO_Game.h / XO_Game.cpp     # Reference X-O implementation & Minimax AI
├── XO-Windows.cpp              # Win32 GUI entry point
├── main.cpp                    # Unified console menu integrating all 11 games
├── dic.txt                     # Dictionary of valid 3-letter words (Game #4)
├── SUS_Game.h / .cpp           # Game #1 (Ahmed)
├── FourInARow.h / .cpp         # Game #2 (Ahmed)
├── TicTacToe5x5.h / .cpp       # Game #3 (Eyad)
├── WordTicTacToe.h / .cpp      # Game #4 (Eyad)
├── MisereTicTacToe.h / .cpp    # Game #5 (Hamad)
├── DiamondTicTacToe.h / .cpp   # Game #6 (Hamad)
├── TicTacToe4x4.h / .cpp       # Game #7 (Youssef)
├── PyramidTicTacToe.h / .cpp   # Game #8 (Youssef)
├── GroupGame1.h / .cpp         # Group Game 1
├── GroupGame2.h / .cpp         # Group Game 2
├── GroupGame3.h / .cpp         # Group Game 3
├── README.md                   # Project overview and build guide
├── PLAN.md                     # Sprint timeline and task checklist
└── team.txt                    # Official team metadata for submission
```
