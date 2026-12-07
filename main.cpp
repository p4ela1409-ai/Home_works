#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

// Пороги оценки цикломатической сложности
constexpr int LOW_THRESHOLD = 10;
constexpr int HIGH_THRESHOLD = 20;

// Уровень сложности модуля/функции
enum class ComplexityLevel { Low, Medium, High };

/**
 * Ввод положительного целого числа (> 0).
 * COMPLEXITY: 3 (один цикл + две проверки условий)
 * LENGTH: 14 строк
 */
int getPositiveInteger(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Ошибка: введите положительное целое число.\n";
    }
}

/**
 * Ввод неотрицательного целого числа (>= 0).
 * COMPLEXITY: 3 (один цикл + две проверки условий)
 * LENGTH: 14 строк
 */
int getInteger(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Ошибка: введите неотрицательное целое число.\n";
    }
}

/**
 * Расчёт цикломатической сложности по формуле М = E - N + 2P.
 * COMPLEXITY: 2 (одно условие валидации)
 * LENGTH: 6 строк
 * Где: N = узлы, E = рёбра, P = компоненты связности
 */
int calculateComplexity(int nodes, int edges, int components) {
    if (nodes <= 0 || edges < 0 || components <= 0) {
        return -1;  // Флаг ошибки
    }
    return edges - nodes + 2 * components;
}

/**
 * Определение уровня сложности на основе рассчитанного значения М.
 * COMPLEXITY: 3 (три ветви сравнения)
 * LENGTH: 10 строк
 */
ComplexityLevel getComplexityLevel(int complexity) {
    if (complexity < LOW_THRESHOLD) {
        return ComplexityLevel::Low;
    } else if (complexity <= HIGH_THRESHOLD) {
        return ComplexityLevel::Medium;
    } else {
        return ComplexityLevel::High;
    }
}

/**
 * Вывод рекомендации по рефакторингу на основе уровня сложности.
 * COMPLEXITY: 3 (switch с тремя ветвями)
 * LENGTH: 14 строк
 */
void printRecommendations(ComplexityLevel level) {
    switch (level) {
        case ComplexityLevel::Low:
            std::cout << "✓ Рекомендация: Код имеет низкую сложность.\n"
                      << "  Структура читаема и проста для тестирования.\n";
            break;
        case ComplexityLevel::Medium:
            std::cout << "⚠ Рекомендация: Средняя сложность.\n"
                      << "  Рассмотрите разделение логики на несколько функций.\n";
            break;
        case ComplexityLevel::High:
            std::cout << "✗ Рекомендация: Высокая сложность.\n"
                      << "  Требуется срочный рефакторинг: разбить на мелкие функции,\n"
                      << "  упростить условия, использовать стратегию проектирования.\n";
            break;
    }
}

/**
 * Основная функция управления потоком программы.
 * COMPLEXITY: 3 (проверка результата calculateComplexity)
 * LENGTH: 25 строк
 */
int main() {
    std::cout << "\n========================================\n";
    std::cout << "  Калькулятор цикломатической сложности\n";
    std::cout << "========================================\n";
    std::cout << "Формула: M = E - N + 2P\n\n";
    
    // Получение входных параметров с валидацией
    int nodes = getPositiveInteger("Количество узлов (N > 0): ");
    int edges = getInteger("Количество рёбер (E >= 0): ");
    int components = getPositiveInteger("Компоненты связности (P > 0): ");
    
    // Расчёт сложности
    int complexity = calculateComplexity(nodes, edges, components);
    if (complexity < 0) {
        std::cerr << "\nОшибка: некорректные параметры для расчёта.\n";
        return EXIT_FAILURE;
    }
    
    // Определение уровня
    ComplexityLevel level = getComplexityLevel(complexity);
    
    // Вывод результатов
    std::cout << "\n========== РЕЗУЛЬТАТЫ ==========\n";
    std::cout << "Введённые параметры:\n"
              << "  N (узлы):        " << nodes << "\n"
              << "  E (рёбра):       " << edges << "\n"
              << "  P (компоненты):  " << components << "\n\n";
    
    std::cout << "Цикломатическая сложность (M): " << complexity << "\n";
    
    // Вывод уровня сложности
    std::string levelStr;
    switch (level) {
        case ComplexityLevel::Low:    levelStr = "Низкая (< 10)"; break;
        case ComplexityLevel::Medium: levelStr = "Средняя (10-20)"; break;
        case ComplexityLevel::High:   levelStr = "Высокая (> 20)"; break;
    }
    std::cout << "Уровень сложности: " << levelStr << "\n\n";
    
    // Вывод рекомендаций
    printRecommendations(level);
    
    std::cout << "\n================================\n\n";
    
    return EXIT_SUCCESS;
}
