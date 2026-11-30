#pragma once

#include <iostream>
#include <string>
#include "Utils.h"

struct Environment
{
    std::string name;      // Название средыы
    double wind_speed;     // скорость ветра в м/с
    double wind_direction; // задаётся градусом относительно оси вдоль которой летит пуля по часовой стрелке
    double g;              // ускорение свободного падения
    double air_density;    // кг/м^3
    Environment();
    Environment(std::string name, double wind_speed_, double wind_direction_, double g_,
                double air_density_ = 1.225);

    /// Вектор скорости ветра в системе координат (x вперёд, y вверх, z вправо)
    maths::vec3 wind_vector() const;

    friend std::ostream &operator<<(std::ostream &stream, const Environment &rhs);
};
