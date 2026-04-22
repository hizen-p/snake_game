/*
 * 贪吃蛇游戏
 * 使用curses库实现控制台贪吃蛇游戏
 * 支持方向键控制蛇的移动，吃食物增长，撞墙或自身死亡重新开始
 */

#include <curses.h>	 // curses库，用于控制台界面
#include <stdlib.h>	 // 标准库，包含rand()等函数
#include <stdio.h>	 // 标准输入输出
#include <pthread.h> // 多线程库，用于处理移动和输入
#include <unistd.h>	 // Unix标准库，包含usleep()

// 蛇节点结构体，存储蛇身每个节点的位置
typedef struct snakeNodeData
{
	int row;					// 行位置
	int cols;					// 列位置
	struct snakeNodeData *next; // 指向下一个节点
} snakeNodeData;

// 全局变量：蛇头和蛇尾指针
snakeNodeData *head = NULL;
snakeNodeData *tail = NULL;

// 食物位置结构体
snakeNodeData food;

// 方向定义
#define UP 1	 // 向上
#define DOWN -1	 // 向下
#define LEFT 2	 // 向左
#define RIGHT -2 // 向右

// 当前移动方向
int direction;

// 初始化curses库
void initCusres(void)
{
	initscr();			  // 初始化curses屏幕
	keypad(stdscr, TRUE); // 启用键盘输入
	noecho();			  // 不回显输入字符
}

// 初始化食物位置，随机生成在游戏区域内
void initFood(void)
{
	food.row = rand() % 19 + 1;	 // 行：1-19
	food.cols = rand() % 19 + 1; // 列：1-19
}

// 判断指定位置是否是食物
int foodLocationJudge(int row, int cols)
{
	if (food.row == row && food.cols == cols)
	{
		return 1; // 是食物
	}

	return 0; // 不是食物
}

// 添加新的蛇节点到蛇尾
void addSnakeNode(snakeNodeData **head_node, int row, int cols)
{
	snakeNodeData *new_node = (snakeNodeData *)malloc(sizeof(snakeNodeData));
	new_node->row = row;
	new_node->cols = cols;
	new_node->next = NULL;

	if (*head_node == NULL)
	{
		*head_node = new_node;
	}
	else
	{
		snakeNodeData *current_node = *head_node;
		while (current_node->next != NULL)
		{
			current_node = current_node->next;
		}
		current_node->next = new_node;
	}
	tail = new_node; // 更新尾节点指针
}

// 初始化蛇，设置初始位置和方向
void initSnake(void)
{
	direction = RIGHT; // 初始方向向右

	snakeNodeData *temp_node;
	// 释放原有蛇身
	while (head != NULL)
	{
		temp_node = head;
		head = head->next;
		free(temp_node);
	}
	// 添加初始蛇身节点
	addSnakeNode(&head, 2, 1);
	addSnakeNode(&head, 2, 2);
	addSnakeNode(&head, 2, 3);
	addSnakeNode(&head, 2, 4);
	addSnakeNode(&head, 2, 5);
}

// 判断指定位置是否是蛇身节点
int nodeLocationJudge(snakeNodeData **head_node, int row, int cols)
{
	snakeNodeData *current_node = *head_node;
	while (current_node != NULL)
	{
		if (current_node->row == row && current_node->cols == cols)
		{
			return 1; // 是蛇身
		}
		current_node = current_node->next;
	}
	return 0; // 不是蛇身
}

// 绘制游戏地图，包括边界、蛇身和食物
void gameMap()
{
	int row, cols;
	move(0, 0); // 移动光标到屏幕左上角
	for (row = 0; row <= 20; row++)
	{
		for (cols = 0; cols <= 20; cols++)
		{
			if (row == 0 || row == 20 || cols == 0 || cols == 20)
			{
				printw("--"); // 边界
			}
			else if (nodeLocationJudge(&head, row, cols))
			{
				printw("[]"); // 蛇身
			}
			else if (foodLocationJudge(row, cols))
			{
				printw("##"); // 食物
			}
			else
			{
				printw("  "); // 空地
			}
		}
		printw("\n");
	}
}

// 删除蛇头节点（当没吃到食物时）
void deleteHeadNode(snakeNodeData **head_node)
{
	if (*head_node == NULL)
		return;

	snakeNodeData *temp_node = *head_node;
	*head_node = (*head_node)->next;
	free(temp_node);
}

// 判断蛇是否死亡（撞墙或撞自己）
int snakeDie(snakeNodeData **head_node)
{
	// 撞墙判断
	if (tail->cols == 20 || tail->cols == 0 || tail->row == 20 || tail->row == 0)
	{
		return 1; // 死亡
	}

	// 撞自己判断
	snakeNodeData *current_node = *head_node;
	while (current_node->next != NULL)
	{
		if (current_node->row == tail->row && current_node->cols == tail->cols)
		{
			return 1; // 死亡
		}
		current_node = current_node->next;
	}
	return 0; // 存活
}

// 蛇移动逻辑
void snakeMove(snakeNodeData **head_node)
{
	// 根据方向添加新节点到尾部
	switch (direction)
	{
	case UP:
		addSnakeNode(head_node, tail->row - 1, tail->cols);
		break;
	case DOWN:
		addSnakeNode(head_node, tail->row + 1, tail->cols);
		break;
	case LEFT:
		addSnakeNode(head_node, tail->row, tail->cols - 1);
		break;
	case RIGHT:
		addSnakeNode(head_node, tail->row, tail->cols + 1);
		break;
	default:
		break;
	}

	// 如果吃到食物，重新生成食物；否则删除头节点
	if (foodLocationJudge(tail->row, tail->cols))
	{
		initFood();
	}
	else
	{
		deleteHeadNode(head_node);
	}

	// 如果死亡，重新初始化蛇
	if (snakeDie(head_node))
	{
		initSnake();
	}
}

// 设置蛇的移动方向，避免反向移动
void directionAbsolute(int new_direction)
{
	if (abs(direction) != abs(new_direction))
	{
		direction = new_direction;
	}
}

// 蛇移动速度控制线程
void *snakeMoveSpeed_thread_2()
{
	while (true)
	{
		snakeMove(&head); // 移动蛇
		gameMap();		  // 绘制地图
		refresh();		  // 刷新屏幕
		usleep(200000);	  // 暂停200毫秒
	}

	return NULL;
}

// 蛇方向控制线程，处理键盘输入
void *snakeMoveDirection_thread_1()
{
	while (true)
	{
		int key_dir = getch(); // 获取键盘输入
		switch (key_dir)
		{
		case KEY_LEFT:
			directionAbsolute(LEFT);
			break;
		case KEY_RIGHT:
			directionAbsolute(RIGHT);
			break;
		case KEY_UP:
			directionAbsolute(UP);
			break;
		case KEY_DOWN:
			directionAbsolute(DOWN);
			break;
		default:
			break;
		}
	}

	return NULL;
}

// 主函数
int main()
{
	pthread_t thread1, thread2; // 线程ID

	initCusres(); // 初始化curses
	initSnake();  // 初始化蛇
	initFood();	  // 初始化食物
	gameMap();	  // 绘制初始地图

	// 创建方向控制线程
	pthread_create(&thread1, NULL, snakeMoveDirection_thread_1, NULL);
	// 创建移动速度线程
	pthread_create(&thread2, NULL, snakeMoveSpeed_thread_2, NULL);

	while (true)
		; // 主循环，保持程序运行

	getch();  // 等待用户输入（实际不会执行到这里）
	endwin(); // 关闭curses

	return 0;
}