#include "MazeGenerator.h"
#include "DeveloperLevel.h"
#include "Wall.h"
#include "Floor.h"
#include <cstdlib>
#include <ctime>

namespace XYZRoguelike
{
	MazeGenerator::MazeGenerator(int width, int height, float tileSize, DeveloperLevel* level) : width(width), height(height), tileSize(tileSize), level(level)
	{
		grid.resize(height, std::vector<bool>(width, false));
	}

	void MazeGenerator::Generate()
	{
		std::srand(std::time(nullptr));

		// Начинаем только с нечётной клетки внутри границы, чтобы между соседними проходами всегда была клетка стены.
		int startX = 1 + 2 * (std::rand() % ((width - 1) / 2));
		int startY = 1 + 2 * (std::rand() % ((height - 1) / 2));

		std::stack<std::pair<int, int>> stack;
		stack.push({startX, startY});
		grid[startY][startX] = true;

		while (!stack.empty())
		{
			auto [x, y] = stack.top();
			stack.pop();

			std::vector<std::pair<int, int>> directions = GetAvailableDirections(x, y);

			if (!directions.empty())
			{
				// Сохраняем текущую клетку для возврата к ней, если выбранное направление приведёт в тупик
				stack.push({x, y});

				std::pair<int, int> dir = directions[std::rand() % directions.size()];
				int nx = x + dir.first;
				int ny = y + dir.second;

				RemoveWall(x, y, nx, ny);

				grid[ny][nx] = true;
				stack.push({nx, ny});
			}
		}

		BuildLevel(); // Карта готова, создаём объёкты
	}

	std::vector<XYZEngine::Vector2Df> MazeGenerator::GetWalkablePositions() const
	{
		std::vector<XYZEngine::Vector2Df> positions;
		for (int y = 0; y < height; ++y)
		{
			for (int x = 0; x < width; ++x)
			{
				if (grid[y][x])
				{
					const float worldX = x * tileSize;
					const float worldY = y * tileSize;

					positions.push_back({worldX, worldY});
				}
			}
		}
		
		return positions;
	}

	std::vector<std::pair<int, int>> MazeGenerator::GetAvailableDirections(int x, int y)
	{
		std::vector<std::pair<int, int>> directions = {{0, -2}, {0, 2}, {-2, 0}, {2, 0}};

		std::vector<std::pair<int, int>> available;

		for (const auto& dir : directions)
		{
			int nx = x + dir.first;
			int ny = y + dir.second;

			if (nx > 0 && nx < width - 1 && ny > 0 && ny < height - 1 && !grid[ny][nx])
			{
				available.push_back(dir);
			}
		}

		return available;
	}

	void MazeGenerator::RemoveWall(int x1, int y1, int x2, int y2)
	{
		// Находим клетку стены между двумя проходами
		const int wallX = (x1 + x2) / 2;
		const int wallY = (y1 + y2) / 2;

		grid[wallY][wallX] = true;
	}
	void MazeGenerator::BuildLevel()
	{
		for (int y = 0; y < height; ++y)
		{
			for (int x = 0; x < width; ++x)
			{
				const float worldX = x * tileSize;
				const float worldY = y * tileSize;

				// Преобразуем карту в объекты мира
				if (grid[y][x])
				{
					level->floors.push_back(std::make_shared<Floor>(worldX, worldY, tileSize, tileSize));
				}
				else
				{
					level->walls.push_back(std::make_shared<Wall>(worldX, worldY, tileSize, tileSize));
				}
			}
		}
	}
}
