#pragma once
#include "DeveloperLevel.h"
#include <vector>
#include <stack>

namespace XYZRoguelike
{
	/*
	Генератор процедурного лабиринта.
	Создаёт сетку лабиринта с помощью алгоритма поиска в глубину (DFS) с возвратом.
	После чего преобразует сетку в объкты Floor и Wall
	*/

	class MazeGenerator
	{
	  public:
		/*
		width - Ширина лабиринта
		height - Высота лабиринта
		level - Уровень, в котором будут дорбавлены пол и стены
		*/
		MazeGenerator(int width, int height, float tileSize, DeveloperLevel* level);
		void Generate(); // Генерирует новый лабиринт и создаёь его объекты на уровне

		std::vector<XYZEngine::Vector2Df> GetWalkablePositions() const;

	  private:
		int width, height;
		const float tileSize;
		DeveloperLevel* level;
		std::vector<std::vector<bool>> grid; // Карта лабиринта false - стена, true - прооход

		std::vector<std::pair<int, int>> GetAvailableDirections(int x, int y); // Возвращает доступные непосещённые направления для генерации
		void RemoveWall(int x1, int y1, int x2, int y2);                       // Открывает проход между двумя соседними клетками
		void BuildLevel();                                                     // Создаёт Floor и Wall на основе готовой сетки
	};
}
