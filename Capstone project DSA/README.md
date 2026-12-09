[Uploading readme.md…]()
# Metro Route Finder (Fewest Stops)

**Course:** 1BAI303 — Data Structures and Applications (III Semester, 2026–27)  
**Assessment:** Capstone AAT (Alternative Assessment Tool)  
**Language:** C (No external data structure libraries)  
**Core Data Structures:** Graph (Adjacency List) + Queue (for Breadth-First Search)

---

## 1. Problem Statement

Commuters in a city metro network frequently need to travel from one station to another while minimizing the number of intermediate stops. This project implements a menu-driven C application that models a metro network and computes the optimal route with the **fewest stops** between any two stations, while handling real-world edge cases such as disconnected stations, duplicate routes, and invalid inputs.

---

## 2. Why Graph + BFS (and Why Not Another Data Structure)?

### Why Graph (Adjacency List) + BFS (Queue)?
* **Natural Modeling:** Metro stations map directly to **vertices ($V$)** and direct two-way tracks between adjacent stations map to **undirected, unweighted edges ($E$)**.
* **Memory Efficiency:** Real metro networks are *sparse* (each station connects to only 1–4 neighbors). An **Adjacency List** uses $O(V + E)$ space, whereas an Adjacency Matrix would waste $O(V^2)$ space storing mostly zeros.
* **Guaranteed Optimal Path:** **Breadth-First Search (BFS)** explores the network level by level using a **Queue (FIFO)**. The first time BFS reaches the destination station, it is mathematically guaranteed to have used the minimum number of edges (fewest stops).

### Why Not Alternatives?
* **Depth-First Search (DFS / Stack):** Explores deeply along one branch before backtracking. It can find *a* path, but it does **not** guarantee the fewest stops.
* **Dijkstra's Algorithm (Priority Queue):** Designed for *weighted* graphs (e.g., shortest distance in km or travel time in minutes). Since every stop has an equal weight of $1$, Dijkstra's adds unnecessary $O((V + E) \log V)$ overhead compared to BFS's linear $O(V + E)$.
* **Trees / Linked Lists:** Cannot represent cycles or interchange loops, which are common in real-world metro networks.

---

## 3. Operations & Time Complexity

Let $V$ be the number of stations (vertices) and $E$ be the number of direct connections (edges).

| Operation | Description | Time Complexity | Space Complexity |
| :--- | :--- | :---: | :---: |
| **Add Station** | Checks for duplicate station names and adds a new vertex to the graph. | $O(V)$ | $O(1)$ |
| **Add Direct Route** | Checks if the edge already exists in the adjacency list, then inserts an undirected edge at the head. | $O(\text{deg}(V))$ | $O(1)$ |
| **Display Network** | Traverses all stations and prints their connected neighbors. | $O(V + E)$ | $O(1)$ |
| **Find Fewest Stops (BFS)** | Uses a custom Queue, `visited` array, and `parent` array to find and reconstruct the shortest path. | $O(V + E)$ | $O(V)$ |
| **Queue Enqueue / Dequeue** | Standard FIFO operations implemented on a static array. | $O(1)$ | $O(1)$ |

---

## 4. Edge Cases Handled

* **Empty Network:** Prevents traversal or route lookup if no stations exist.
* **Full Capacity:** Rejects new stations once `MAX_STATIONS` is reached.
* **Duplicate Entries:** Blocks duplicate station names (case-insensitive) and duplicate direct routes.
* **Self-Loops:** Prevents connecting a station to itself.
* **Same Start & Destination:** Immediately reports `0 stops` without running BFS.
* **Unreachable / Disconnected Stations:** Gracefully informs the user when no path exists.
* **Invalid Input:** Clears the input buffer on non-numeric menu choices or out-of-range station IDs.

---

## 5. How to Run in VS Code

### Prerequisites
1. **VS Code** installed with the **C/C++** extension (by Microsoft).
2. **GCC Compiler** installed (e.g., MinGW-w64 on Windows, Xcode Command Line Tools on macOS, or `build-essential` on Linux).

### Steps to Compile and Run
1. Open the project folder in VS Code (`File` → `Open Folder...`).
2. Open the integrated terminal using `` Ctrl + ` `` (or `Terminal` → `New Terminal`).
3. Compile the program:
   ```bash
   gcc metro_route.c -o metro_route
   ```
4. Run the executable:
   * **Windows (PowerShell / CMD):**
     ```powershell
     .\metro_route.exe
     ```
   * **macOS / Linux:**
     ```bash
     ./metro_route
     ```

*(Tip: To preview this `README.md` file inside VS Code, press `Ctrl + Shift + V` on Windows/Linux or `Cmd + Shift + V` on macOS.)*

---

## 6. Sample Run

```text
Sample Metro Network loaded!

====== METRO ROUTE FINDER (BFS) ======
1. View Metro Network
2. Add New Station
3. Add Direct Route (Connection)
4. Find Route with Fewest Stops
5. Exit
Enter choice: 4

--- Metro Network Map ---
[0] Majestic        -> Jayanagar, Cubbon Park
[1] MG Road         -> Indiranagar, Cubbon Park
[2] Indiranagar     -> Silk Board, MG Road
[3] Cubbon Park     -> MG Road, Majestic
[4] Jayanagar       -> Silk Board, Majestic
[5] Silk Board      -> Indiranagar, Jayanagar
-------------------------
Enter Start Station ID and End Station ID: 0 2

=== Optimal Route (Fewest Stops) ===
Total Stops: 3
Path: Majestic -> Cubbon Park -> MG Road -> Indiranagar
====================================
```

*(Optional: Add screenshots of your VS Code terminal output here before final submission.)*

---

## 7. Team Members & Roles

| Name | USN | Role / Contributions |
| :--- | :--- | :--- |
| **[Member 1 Name]** | `[USN 1]` | Graph & Queue data structure implementation, memory management |
| **[Member 2 Name]** | `[USN 2]` | BFS algorithm, path reconstruction, edge-case testing |
| **[Member 3 Name]** | `[USN 3]` | Menu-driven UI, `README.md`, `AI_LOG.md`, and PPT slides |
