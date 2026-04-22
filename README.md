# 贪吃蛇游戏 (Snake Game)

这是一个用C语言实现的控制台贪吃蛇游戏，使用curses库进行界面绘制和键盘输入处理。该项目旨在教学C语言编程中的关键概念，包括数据结构、多线程编程、游戏循环和用户界面处理。

## 项目简介

贪吃蛇游戏是一个经典的益智游戏，玩家控制蛇吃食物增长长度，避免撞墙或撞到自己。游戏使用链表存储蛇身，多线程处理蛇的自动移动和用户输入。

## 功能特性

- **蛇的移动**：支持上下左右四个方向移动，使用方向键控制。
- **食物生成**：随机生成食物，蛇吃到食物后增长长度。
- **碰撞检测**：检测蛇是否撞墙或撞到自己，死亡后重新开始。
- **实时更新**：使用多线程实现蛇的自动移动和地图刷新。
- **控制台界面**：使用curses库绘制游戏地图。

## 代码结构

### 数据结构

- **`snakeNodeData` 结构体**：表示蛇的每个节点，包含行(row)、列(cols)和指向下一个节点的指针(next)。蛇身使用单向链表存储。

### 全局变量

- `head` 和 `tail`：蛇头和蛇尾的指针。
- `food`：食物位置。
- `direction`：当前移动方向。

### 宏定义

- `UP`, `DOWN`, `LEFT`, `RIGHT`：方向常量。

### 函数说明

1. **`initCusres()`**：初始化curses库，设置键盘输入和屏幕模式。
2. **`initFood()`**：随机生成食物位置。
3. **`foodLocationJudge(row, cols)`**：判断指定位置是否是食物。
4. **`addSnakeNode(head_node, row, cols)`**：在蛇尾添加新节点。
5. **`initSnake()`**：初始化蛇的初始位置和方向，释放原有蛇身。
6. **`nodeLocationJudge(head_node, row, cols)`**：判断指定位置是否是蛇身。
7. **`gameMap()`**：绘制游戏地图，包括边界、蛇身和食物。
8. **`deleteHeadNode(head_node)`**：删除蛇头节点（当没吃食物时）。
9. **`snakeDie(head_node)`**：判断蛇是否死亡（撞墙或撞自己）。
10. **`snakeMove(head_node)`**：处理蛇的移动逻辑，包括添加新节点、吃食物和死亡检测。
11. **`directionAbsolute(new_direction)`**：设置新方向，避免反向移动。
12. **`snakeMoveSpeed_thread_2()`**：蛇移动速度控制线程，循环移动蛇、绘制地图和刷新屏幕。
13. **`snakeMoveDirection_thread_1()`**：蛇方向控制线程，处理键盘输入。
14. **`main()`**：主函数，初始化游戏，创建线程并进入主循环。

### 线程使用

- **线程1**：`snakeMoveDirection_thread_1`，负责监听键盘输入，更新方向。
- **线程2**：`snakeMoveSpeed_thread_2`，负责定时移动蛇和刷新界面。

## 教学要点

这个项目涵盖了C语言编程的多个重要概念：

1. **数据结构**：使用链表实现蛇身的动态存储和操作。
2. **指针和内存管理**：动态分配和释放内存（malloc/free）。
3. **多线程编程**：使用pthread库创建和管理线程，实现并发处理。
4. **游戏循环**：理解游戏的主循环和事件驱动编程。
5. **用户界面**：使用curses库进行控制台图形绘制和输入处理。
6. **条件判断和循环**：在游戏逻辑中使用if-else和switch语句。
7. **函数模块化**：将代码分解为多个函数，提高可读性和可维护性。
8. **随机数生成**：使用rand()函数生成食物位置。
9. **错误处理**：基本的边界检查和碰撞检测。

## 特殊库介绍

本项目使用了两个特殊的库来实现游戏的功能：

- **curses 库**：这是一个用于创建文本用户界面的库，允许程序控制控制台屏幕的显示和键盘输入。在这个项目中，curses 库用于绘制游戏地图（包括边界、蛇身和食物）、处理键盘输入以及刷新屏幕显示，使得游戏具有良好的控制台界面体验。

- **pthread 库**：POSIX 线程库，用于多线程编程。在这个项目中，pthread 库用于创建两个独立的线程：一个线程负责控制蛇的移动速度和定时更新，另一个线程负责监听和处理用户的方向输入，实现并发执行，避免单线程阻塞。

这些库的选择使得项目能够实现实时交互和并发处理，是C语言游戏开发中的重要工具。

## 依赖项

- **curses库**：用于控制台界面。在Linux/Mac上通常已安装，在Windows上需要安装PDCurses或类似库。
- **pthread库**：用于多线程。在Linux/Mac上通常可用，在Windows上需要MinGW或类似环境。
- **unistd.h**：Unix标准库，包含usleep()函数。在Windows上可能需要替代实现。

## 编译和运行

### Linux/Mac环境

1. 确保安装了gcc和curses库：
   ```bash
   sudo apt-get install libncurses5-dev  # Ubuntu/Debian
   # 或
   brew install ncurses  # macOS
   ```

2. 编译代码：
   ```bash
   gcc snake.c -o snake -lncurses -lpthread
   ```

3. 运行游戏：
   ```bash
   ./snake
   ```

### Windows环境

1. 安装MinGW和PDCurses：
   - 下载并安装MinGW。
   - 下载PDCurses库并配置include和lib路径。

2. 编译代码：
   ```bash
   gcc snake.c -o snake.exe -lpdcurses -lpthread
   ```

3. 运行游戏：
   ```bash
   snake.exe
   ```

## 游戏操作

- 使用方向键（↑↓←→）控制蛇的移动方向。
- 蛇会自动向前移动，吃到食物（##）后增长长度。
- 避免撞到墙（--）或自己的身体（[]），否则游戏重新开始。

## 扩展建议

- 添加分数显示。
- 实现不同难度级别（改变移动速度）。
- 添加暂停功能。
- 使用图形库（如SDL）实现图形版本。

这个项目适合作为C语言入门到中级的教学案例，帮助学生理解实际编程中的综合应用。</content>
<parameter name="filePath">d:\one\ws_share\README.md