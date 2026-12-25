#pragma once
#include "LevelConfig.h"
#include <vector>
#include <cstddef>

namespace XYZRoguelike
{
	class LevelManager
	{
	  public:
		LevelManager();								 // Заполняем контейнер конфигурацией уровня

		const LevelConfig& GetCurrentConfig() const; // Возвращаем конфигурация
		std::size_t GetCurrentLevelIndex() const;	 // Вовзращаем индекс уровня
		bool HasNextLevel() const;					 // Проверка наличия следующего уровня
		bool AdvanceToNextLevel();					 // Переход к следующей конфигурации
		void Reset();								 // Возврат индекса к началу игры

	  private:
		std::vector<LevelConfig> levels; // Все конфигурации уровней
		std::size_t currentLevelIndex = 0;	 // Индекс текущего уровня. Старт с 0
	};
}
