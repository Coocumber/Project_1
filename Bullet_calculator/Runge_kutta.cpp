#include "Runge_kutta.h"
/**
 * @brief Правые части уравнений dY/dt = f(t, Y)
 * 
 * @param t момент времени
 * @param s состояние системы
 * @param g ускорение свободного падения
 * @param k коэффициент сопротивления
 * @param m масса пули
 * @return State производные состояния системы
 */
State derivatives(double t, const State& s, double g, double k, double m, const maths::vec3& wind) 
{
    // скорость пули относительно воздуха
    maths::vec3 v_rel = s.velocity - wind;

    double drag = (m > 0 ? k / m : 0.0) * maths::length(v_rel); // k/m * v_rel

    // a = -(k/m)*|v_rel|*v_rel + g
    maths::vec3 acceleration = (-drag) * v_rel + maths::vec3{0, -g, 0};

    return {s.velocity, acceleration};
}

/**
 * @brief Один шаг метода РК4
 * 
 * @param t начальное время
 * @param s состояние системы
 * @param dt малый шаг времени в секундах
 * @param g ускорение свободного падения
 * @param k коэффициент сопротивления
 * @param m масса
 * @return State состояние системы после шага
 */
State rk4_step(double t, const State& s, double dt, double g, double k, double m, const maths::vec3& wind) 
{
    State k1 = derivatives(t, s, g, k, m, wind);

    State s2 = {s.coordinates + k1.coordinates * (0.5 * dt),
                s.velocity    + k1.velocity    * (0.5 * dt)};
    State k2 = derivatives(t + 0.5 * dt, s2, g, k, m, wind);

    State s3 = {s.coordinates + k2.coordinates * (0.5 * dt),
                s.velocity    + k2.velocity    * (0.5 * dt)};
    State k3 = derivatives(t + 0.5 * dt, s3, g, k, m, wind);

    State s4 = {s.coordinates + k3.coordinates * dt,
                s.velocity    + k3.velocity    * dt};
    State k4 = derivatives(t + dt, s4, g, k, m, wind);
    
    return
    {
        s.coordinates + (dt / 6.0) * (k1.coordinates + 2.0 * k2.coordinates +
                                      2.0 * k3.coordinates + k4.coordinates),
        s.velocity    + (dt / 6.0) * (k1.velocity + 2.0 * k2.velocity +
                                      2.0 * k3.velocity + k4.velocity)
    };
}