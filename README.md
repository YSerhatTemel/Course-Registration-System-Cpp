# Course Registration System & Campus Simulation (C++)

This project is a C++ application designed to simulate a university course registration process and campus navigation. It optimizes course selection based on academic value and simulates student movement between classrooms using graph algorithms.

> **⚠️ Important Note:** This project was developed under strict assignment constraints. **Standard Template Library (STL) components (such as `std::vector`, `std::list`, `std::algorithm`) were NOT used.** Instead, custom dynamic data structures (templates) and algorithms were implemented manually.

## 🚀 Key Features

The project consists of two main modules:

### 1. Course Selection Module (0/1 Knapsack Algorithm)
This module selects the optimal combination of courses for a student to maximize their total "Importance Score" without exceeding their maximum ECTS (Credit) limit.
* **Algorithm:** Dynamic Programming (0/1 Knapsack Problem).
* **Logic:**
    * Base Score = ECTS value.
    * **+20 points** for Compulsory courses.
    * **+10 points** for Elective courses.
    * **+5 points** for each course it is a prerequisite for.

### 2. Campus Simulation Module (Dijkstra's Algorithm)
This module simulates the student's daily schedule by calculating the shortest paths between classrooms (nodes) in the campus graph.
* **Algorithm:** Dijkstra's Shortest Path Algorithm.
* **Simulation Rules:**
    * Campus entrance is Node 100.
    * Student walking speed is fixed at **80 meters/minute**.
    * Classes start every hour on the hour.
    * If a student arrives late due to distance, they must wait for the next hour's session.

## 🛠️ Technical Details

* **Language:** C++
* **Paradigm:** Object-Oriented Programming (OOP)
* **Data Structures:**
    * Custom Template Class (`Liste<T>`) for dynamic arrays.
    * Structs for student (`Ogrenci`) and course (`Ders`) data.
    * Adjacency Matrix for Graph representation.
* **File I/O:** Custom parsing of tab-separated `.txt` files.
* **Localization:** Supports Turkish character encoding via `setlocale`.

## 📂 File Structure

* `main.cpp`: The main driver code containing the simulation loop.
* `Proje.h`: Header file containing class definitions, structs, and function prototypes.
* `dersler.txt`: Input data containing available courses, credits, and prerequisites.
* `ogrenciler.txt`: Input data containing student IDs and ECTS limits.
* `derslikler.txt`: Input data representing the campus map (distance matrix).
* `proje-raporu.pdf`: Project report (in Turkish).

## ⚙️ How to Build and Run

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/YSerhatTemel/Course-Registration-System-Cpp.git
    cd Course-Registration-System-Cpp
    ```
2.  **Compile the code:**
    You can use any standard C++ compiler (GCC, Clang, MSVC).
    ```bash
    g++ main.cpp -o CourseSystem
    ```
3.  **Run the executable:**
    Ensure the `.txt` input files are in the same directory as the executable.
    ```bash
    ./CourseSystem
    ```

## 📊 Outputs

Upon execution, the program generates two report files:

1.  **`dersKaydi.txt` (Course Registration):** Lists the selected courses for each student, total ECTS used, and the total Importance Score achieved.
2.  **`rapor.txt` (Simulation Report):** Details the student's daily journey, including arrival times at classrooms and any missed classes due to time constraints.

---
*Developed as a project for the Algorithm Design and Analysis course.*