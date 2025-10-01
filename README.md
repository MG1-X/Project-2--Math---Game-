# Math Quiz Game 🎮➕➖✖️➗  

## 📌 Overview
**Math Quiz Game** is a simple C++ console-based project designed to practice math operations interactively.  
The game generates random questions depending on difficulty and operation type, then checks answers and shows results.  

At the end, the player gets a summary result showing **Pass ✅** or **Fail ❌**.  

---

## 🚀 Features
- 🎚️ Select difficulty: `Easy`, `Medium`, `Hard`, `Mix`.  
- ➕➖✖️➗ Select operation type: `Add`, `Sub`, `Multi`, `Div`, `Mix`.  
- ✅❌ Auto-correction with the right answer shown when wrong.  
- 📊 Shows number of correct and wrong answers.  
- 🔁 Option to replay the game.  

---

## 🛠️ Tech Stack
- **Language**: C++  

### 📚 Libraries Used
```cpp
#include <iostream>   // For input/output (cin, cout)
#include <cstdlib>    // For rand(), srand()
#include <ctime>      // For time() to seed randomness
#include <string>     // For using std::string
