// Battleship.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <iomanip>
#include <time.h>
#include <stdlib.h> // функции и генератор случайных чисел

const int N = 10;
const int S = 10;
const int shipLen[S] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };

enum Shoot
{
	Missed,			// Промах
	Hit,			// Ранен
	Sunk,			// Убит
};

// Поле и объекты на нём
struct Player
{
	int field[N][N] = {};
	bool hits[N][N] = {};
	int ships[S] = {};
};

// Проверка на оставшиеся корабли
bool alive(const Player& pl)
{
	for (auto s : pl.ships)
	{
		if (s)
		{
			return true;
		}
	}
	return false;
}

// Ручная расстановка кораблей
void printField(const Player& pl, bool hide)
{
	std::cout << "  ";
	for (int j = 0; j < N; ++j)
	{
		std::cout << ' ' << j + 1;
	}
	std::cout << '\n';
	for (int i = 0; i < N; ++i)
	{
		std::cout << std::setw(2) << i + 1;
		for (int j = 0; j < N; ++j)
		{
			std::cout << ' ';
			if (pl.hits[i][j])
			{
				if (pl.field[i][j])
				{
					std::cout << '*';
				}
				else
				{
					std::cout << 'x';
				}
			}
			else if (!hide && pl.field[i][j])
			{
				std::cout << 'О';
			}
			else
			{
				std::cout << '.';
			}
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}

// Проверка расстановки
bool checkShip(const Player& pl, int x, int у, int len, bool v)
{
	if (x < 0 || у < 0)
	{
		return false;
	}
	int endx = v ? x : x + len - 1;
	int endy = v ? у + len - 1 : у;
	if (endx >= N || endy >= N)
	{
		return false;
	}
	for (int i = -1; i <= len; ++i)
	{
		for (int j = -1; j <= 1; ++j)
		{

			int xx = v ? x + j : x + i;
			int yy = v ? у + i : у + j;
			if (xx >= 0 && xx < N && yy >= 0 && yy < N)
			{
				if (pl.field[yy][xx])
				{

					return false;
				}
			}
		}
	}
	return true;
}

// Установка кораблей (авторасстановка)
void placeShip(Player& pl, int x, int y, int type, bool v)
{
	int len = shipLen[type];
	for (int i = 0; i < len; ++i)
	{
		int xx = v ? x : x + i;
		int yy = v ? y + i : y;
		pl.field[yy][xx] = type + 1;
		pl.ships[type] = len;
	}
}

// Авторасстановка кораблей
void generateAllShipPlaces(Player& pl)
{
	int x, y;
	for (int s = 0; s < S; ++s)
	{
		bool v;
		do
		{

			x = rand() % N;
			y = rand() % N;
			v = rand() % 2;
		} while (!checkShip(pl, x, y, shipLen[s], v));
		placeShip(pl, x, y, s, v);
	}
}

Shoot shoot(Player& pl, int x, int y)
{
	if (!pl.hits[y][x])
	{
		pl.hits[y][x] = true;
		if (pl.field[y][x])
		{
			if (!--pl.ships[pl.field[y][x] - 1])
			{
				std::cout << "Убит!\n";
				for (int i = 0; i < N; ++i)
				{
					for (int j = 0; j < N; ++j)
					{
						if (pl.field[i][j] == pl.field[y][x])
						{
							for (int ii = i - 1; ii <= i + 1; ++ii)
							{
								for (int jj = j - 1; jj <= j + 1; ++jj)
								{
									if (ii >= 0 && ii < N && jj >= 0 && jj < N)
									{
										pl.hits[ii][jj] = true;
									}
								}
							}
						}
					}
				}
				return Sunk;
			}
			else
			{
				std::cout << "Ранен.! \n ";
				return Hit;
			}
		}
		else
		{
			std::cout << "Мимо! \n ";
		}
	}
	return Missed;
}

int main()
{
	setlocale(LC_ALL, "Russian");	// Для корректного отображения кириллицы

	srand((int)time(NULL));			// Перезапуск генератора случайных чисел, привязка ко времени
	Player player, computer;
	int shipX = -1, shipY;
	int x, y;
	// расстановка кораблей игрока
	std::cout << "Автоматическая (случайная) или ручная расстановка кораблей игрока? (Y - автоматическая / N - ручная):";
	std::string autoLocation = "N";
	autoLocation = std::cin.get();
	if (autoLocation == "Y" || autoLocation == "y" || autoLocation == "Д" || autoLocation == "д"
		|| autoLocation == "Н" || autoLocation == "н" || autoLocation == "L" || autoLocation == "l")
	{
		// Автоматическая расстановка кораблей игрока
		generateAllShipPlaces(player);
	}
	else
	{
		// Ручная расстановка кораблей игрока
		for (int s = 0; s < S; ++s)
		{

			printField(player, false);
			char c;
			bool v = false;
			do
			{
				std::cout << "Введите позицию для корабля " << s + 1
					<< " (" << shipLen[s] << " - палубный) (x, y"
					<< (shipLen[s] > 1 ? ", v" : "") << "): ";
				std::cin >> x >> y;
				if (shipLen[s] > 1)
				{
					std::cin >> c;
					v = c == 'v' || c == 'V';
				}
				--x;
				--y;

			} while (!checkShip(player, x, y, shipLen[s], v));
			placeShip(player, x, y, s, v);
		}
	}

	// расстановка кораблей компьютера
	generateAllShipPlaces(computer);

	// !!!!!!!!!!!
	while (true)
	{
		// ход Комьютера
		while (alive(player))
		{
			std::cout << "Поле игрока: \n";
			printField(player, false);
			if (shipX == -1)
			{
				int len = 0;
				for (int i = 0; !len && i < S; ++i)
				{
					if (player.ships[i])
					{
						len = shipLen[i];
					}
				}
				do
				{
					x = rand() % N;
					y = rand() % N;
				} while (player.hits[y][x] || (x + y) % len != 0);
			}
			else
			{
				x = -1;
				for (int j = shipX - 1; j >= 0; --j)
				{
					if (!player.hits[shipY][j])
					{

						x = j;
						y = shipY;
						break;
					}
					else if (!player.field[shipY][j])
					{
						break;
					}
				}
				if (x < 0)
				{
					for (int j = shipX + 1; j < N; ++j)
					{


						if (!player.hits[shipY][j])
						{

							x = j;
							y = shipY;
							break;
						}
						else if (!player.field[shipY][j])
						{
							break;
						}
					}
				}
				if (x < 0)
				{
					for (int i = shipY - 1; i >= 0; --i)
					{


						if (!player.hits[i][shipX])
						{

							x = shipX;
							y = i;
							break;
						}
						else if (!player.field[i][shipX])
						{
							break;
						}
					}
				}
				if (x < 0)
				{
					for (int i = shipY + 1; i < N; ++i)
					{
						if (!player.hits[i][shipX])
						{
							x = shipX;
							y = i;
							break;
						}
						else if (!player.field[i][shipX])
						{
							break;
						}
					}
				}
			}
			std::cout << "Ход противника: " << x + 1 << ",	" << y + 1 << "\n";
			Shoot s = shoot(player, x, y);
			if (s == Hit && shipX < 0)
			{
				shipX = x;
				shipY = y;
			}
			else if (s == Sunk)
			{
				shipX = -1;
			}
			else if (s == Missed)
			{
				std::cout << "Поле игрока: \n";
				printField(player, false);
				break;
			}
		}
		if (!alive(player))
		{

			std::cout << "Поле игрока: \n";
			printField(player, false);
			std::cout << "Противник победил! \nBoт корабли противника: \n";
			printField(computer, false);
			break;
		}
		// ход игрока
		while (alive(computer))
		{
			std::cout << "Поле противника: \n";
			printField(computer, true);
			do
			{

				std::cout << "Куда будете стрелять (x, y)? ";
				std::cin >> x >> y;
				--x;
				--y;
			} while (x < 0 || y < 0 || x >= N || y >= N || computer.hits[y][x]);
			if (shoot(computer, x, y) == Missed)
			{
				std::cout << "Поле противника: \n";
				printField(computer, true);
				break;
			}
		}
		if (!alive(computer))
		{

			std::cout << "Поле противника: \n";
			printField(computer, false);
			std::cout << "Вы выиграли! \n";
			break;
		}
	}
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
// SeaBattleBook.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
