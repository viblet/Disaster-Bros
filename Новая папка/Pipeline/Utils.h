#pragma once
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <cstdlib>
#include <conio.h>

using namespace std;

// Объявления функций
void GotoXY(int x, int y);
void SetColor(int color);
void HideCursor();
void ClearScreen();
void SetRussianConsole();  // Новая функция для настройки консоли

// Константы цветов
#define WHITE 7
#define RED 12
#define GREEN 10
#define BLUE 9
#define PURPLE 13
#define DARK_RED 4
#define YELLOW 14
#define CYAN 11

// Клавиши
#define KEY_C 67
#define KEY_c 99
#define KEY_V 86
#define KEY_v 118