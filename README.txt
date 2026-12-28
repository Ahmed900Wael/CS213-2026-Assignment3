================================================================================
CS213: Object-Oriented Programming — Assignment 3 (Part 2)
Board Game Framework & Variant Suite
Faculty of Computers and Artificial Intelligence, Cairo University (FCAI-CU)
Instructor: Prof. Dr. Mohammad El-Ramly
Sections: S15, S16 (TA: Aya)
Repository: https://github.com/Ahmed900Wael/CS213-2026-Assignment3
================================================================================

1. TEAM MEMBERS & GAME OWNERSHIP
--------------------------------------------------------------------------------
- Ahmed Wael Mohamed (20250073 | S15 | 20250073@stud.fci-cu.edu.eg)
  GitHub: Ahmed900Wael
  Games:  #1 SUS (SUS_Game.h/.cpp)
          #2 Four-in-a-row (FourInARow.h/.cpp)
          #13 Memory XO (Memory_XO.h/.cpp - Group)
          #12 Ultimate XO (Ultimate_XO.h/.cpp - Group)
  Role:   Repository Lead, PR Reviews, main.cpp Unified Menu Integration

- Eyad Waleed (20250101 | S15 | 20250101@stud.fci-cu.edu.eg)
  GitHub: Fierce711x
  Games:  #3 5x5 Tic-Tac-Toe (FiveByFive_XO.h/.cpp)
          #4 Word Tic-Tac-Toe (Word_XO.h/.cpp, dic.txt)
          #13 Memory XO (Memory_XO.h/.cpp - Group)
          #12 Ultimate XO (Ultimate_XO.h/.cpp - Group)

- Hamad Essam (20250202 | S16 | 20250202@stud.fci-cu.edu.eg)
  GitHub: Aura29467
  Games:  #5 Misere Tic-Tac-Toe (Misere_XO.h/.cpp)
          #6 Diamond Tic-Tac-Toe (Diamond_XO.h/.cpp)
          #10 Obstacles XO (Obstacle_XO_Game.h/.cpp - Group)
          #12 Ultimate XO (Ultimate_XO.h/.cpp - Group)

- Youssef Mohamed Osman (20250791 | S16 | 20250791@stud.fci-cu.edu.eg)
  GitHub: yoyomosman2015-dotcom
  Games:  #7 4x4 Moving Tic-Tac-Toe (FourByFour_XO.h/.cpp)
          #8 Pyramid Tic-Tac-Toe (Pyramid_XO.h/.cpp)
          #10 Obstacles XO (Obstacle_XO_Game.h/.cpp - Group)
          #12 Ultimate XO (Ultimate_XO.h/.cpp - Group)

Note: No bonus tasks, custom Smart AI players, or GUI extensions were
implemented. All computer opponents use bgf::RandomPlayer<char>.

2. PREREQUISITES
--------------------------------------------------------------------------------
- C++20 compatible compiler (e.g., g++ via MSYS2/MinGW-w64 on Windows, GCC on
  Linux, or Clang on macOS).
- Ensure BoardGame_Framework.h and dic.txt are in the same root directory as
  main.cpp and all game source files.

3. COMPILATION & EXECUTION
--------------------------------------------------------------------------------
Open a terminal in the project root directory and run the following command
(explicitly excluding XO-Windows.cpp, which is an unused Win32 template that
causes linker errors without -lgdi32):

  g++ -std=c++20 -Wall main.cpp XO_Game.cpp SUS_Game.cpp FourInARow.cpp FiveByFive_XO.cpp Word_XO.cpp Misere_XO.cpp Diamond_XO.cpp FourByFour_XO.cpp Pyramid_XO.cpp Obstacle_XO_Game.cpp Memory_XO.cpp Ultimate_XO.cpp -o BoardGameSuite.exe

To run the compiled application:

  ./BoardGameSuite.exe

(On Windows Command Prompt, run: BoardGameSuite.exe)

* Low disk space tip: If g++ fails with "No space left on device" when writing
  temporary assembly files, add the -pipe flag right after -Wall.

4. INCLUDED GAMES IN THE UNIFIED MENU
--------------------------------------------------------------------------------
- Classic X-O (Reference Game)
- #1  SUS
- #2  Four-in-a-row
- #3  5x5 Tic-Tac-Toe
- #4  Word Tic-Tac-Toe (requires dic.txt in the working directory)
- #5  Misere Tic-Tac-Toe
- #6  Diamond Tic-Tac-Toe
- #7  4x4 Moving Tic-Tac-Toe
- #8  Pyramid Tic-Tac-Toe
- #10 Obstacles Tic-Tac-Toe
- #12 Ultimate Tic-Tac-Toe
- #13 Memory Tic-Tac-Toe

5. ADDITIONAL NOTES
--------------------------------------------------------------------------------
- Do NOT compile with `g++ *.cpp` if XO-Windows.cpp is present in the folder,
  as it calls Win32 GDI functions and will trigger an undefined reference to
  `__imp_CreateFontA`.
- Word Tic-Tac-Toe loads valid 3-letter words from `dic.txt`. Keep `dic.txt`
  in the same directory from which you execute BoardGameSuite.exe.
================================================================================