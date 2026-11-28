#pragma once
// ============================================================================
// ВАРИАНТ: 77. Система расчета эффективности использования трудовых ресурсов
// Студент: Черкасова Елизавета Алексеевна, Группа: УИБО-02-25.
//
// Входные параметры:
// 1. volume (объем_продукции): от 0 до 10^12
// 2. staff_count (численность_персонала): от 1 до 10^6
// 3. actual_time (фактическое_время): от 1 до 8760 часов
// 4. normative_time (нормативное_время): от 1 до 8760 часов
//
// Выходные значения:
// 1. Производительность труда (на одного работника)
// 2. Коэффициент использования рабочего времени (%)
// 3. Резервы роста (%)
// ============================================================================

#include <string>
#include <cmath>
#include "../../json.hpp"

namespace TaskVariant {

    // ------------------------------------------------------------------------
    // Структура входных данных. Соответствует полям JSON-запроса.
    // ------------------------------------------------------------------------
    struct Input {
        double volume;            // объем_продукции (от 0 до 10^12)
        double staff_count;       // численность_персонала (от 1 до 10^6)
        double actual_time;       // фактическое_время (от 1 до 8760 часов)
        double normative_time;    // нормативное_время (от 1 до 8760 часов)
    };

    // ------------------------------------------------------------------------
    // Структура выходных данных. Соответствует полям JSON-ответа.
    // ------------------------------------------------------------------------
    struct Output {
        double productivity;        // "Производительность труда: X.xx"
        double time_utilization;    // "Коэффициент использования рабочего времени: Y.yy%"
        double growth_reserve;      // "Резервы роста: Z.zz%"
    };

    // ------------------------------------------------------------------------
    // Проверка входных данных.
    // Возвращает "" если всё ок, иначе — текст ошибки.
    // ------------------------------------------------------------------------
    inline std::string validate(const Input& in) {
        if (in.volume < 0.0 || in.volume > 1e12)
            return "volume must be in [0, 1e12]";

        if (in.staff_count < 1.0 || in.staff_count > 1e6)
            return "staff_count must be in [1, 1e6]";

        if (in.actual_time < 1.0 || in.actual_time > 8760.0)
            return "actual_time must be in [1, 8760]";

        if (in.normative_time < 1.0 || in.normative_time > 8760.0)
            return "normative_time must be in [1, 8760]";
        return "";

    }

    // ------------------------------------------------------------------------
    // Основные расчёты. 
    // Алгоритм:
    // 1. Расчет производительности труда на одного работника = volume / staff_count
    // 2. Определение коэффициента использования рабочего времени = (actual_time / normative_time) * 100
    // 3. Выявление резервов повышения эффективности = 100 - coefficient
    // 4. Сравнение с нормативными значениями 
    // 5. Форматирование с указанием потенциала улучшений
    // ------------------------------------------------------------------------
    inline Output calculate(const Input& in) {
        Output out{};

        // 1. Расчет производительности труда на одного работника
        // Базовая формула: Объем продукции / Численность персонала
        if (in.staff_count > 0) 
        {
            out.productivity = in.volume / in.staff_count;
        }
        else 
        {
            out.productivity = 0.0;
        }

        // 2. Определение коэффициента использования рабочего времени
        // Формула: (Фактическое время / Нормативное время) * 100%
        if (in.normative_time > 0)
        {
            out.time_utilization = (in.actual_time / in.normative_time) * 100.0;
        }
        else 
        {
            out.time_utilization = 0.0;
        }
        // 3. Выявление резервов повышения эффективности
        // Резервы = 100% - Коэффициент использования (если коэффициент < 100%)
        out.growth_reserve = 100.0 - out.time_utilization;
       
        // Резервы не могут быть отрицательными (если переработка, то резервов нет)
        if (out.growth_reserve < 0.0)
        {
            out.growth_reserve = 0.0;
        }

        return out;
    }

    // ------------------------------------------------------------------------
    // Разбор JSON-тела запроса в Input.
    // Достаём числа по ключам. Простой парсер подходит для плоских JSON.
    // ------------------------------------------------------------------------
    inline Input parse(const std::string& body) {
        Input in{};

        auto get_d = [&](const std::string& key) -> double {
            auto p = body.find("\"" + key + "\"");
            if (p == std::string::npos) return 0.0;
            p = body.find(':', p);
            if (p == std::string::npos) return 0.0;
            try { return std::stod(body.substr(p + 1)); }
            catch (...) { return 0.0; }
        };

        in.volume = get_d("volume");
        in.staff_count = get_d("staff_count");
        in.actual_time = get_d("actual_time");
        in.normative_time = get_d("normative_time");

        return in;
    }

    // ------------------------------------------------------------------------
    // Формирование JSON-ответа из Output.
    // ------------------------------------------------------------------------
    inline std::string to_json(const Output& out) {
        JObj o;
        o.num("productivity", out.productivity);
        o.num("time_utilization_coeff", out.time_utilization);
        o.num("growth_reserves", out.growth_reserve);
        return o.str();
    }

} // namespace TaskVariant
