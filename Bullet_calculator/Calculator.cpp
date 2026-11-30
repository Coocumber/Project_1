#include "Calculator.h"

namespace
{
    constexpr double REFERENCE_CD = 0.21;     // упрощённый Cd эталонной пули G1 для V ~ 0.2 - 0.7 M
    constexpr double LB_IN2_TO_KG_M2 = 703.0696; // коэффициент перевода из lb/in^2 в кг/м^2

    // k такой, что a_drag = (k/m)*|v_rel|*v_rel = rho*Cd/(2*BC_SI) * v^2
    double drag_coefficient(const Bullet &bullet, const Environment &env, double mass_kg)
    {
        if (bullet.ballistic_coefficient <= 0)
        {
            return 0.0;
        }

        double bc_si = bullet.ballistic_coefficient * LB_IN2_TO_KG_M2; // перевод BC в СИ
        return mass_kg * maths::PI * env.air_density * REFERENCE_CD / (8.0 * bc_si); //вычисление коэффициента сопротивления
    }
}

Calculator::Calculator(Bullet &bullet_, Environment &environment_,
     Task_param &start_params_) : 
     bullet(bullet_), environment(environment_), 
     start_params(start_params_)
{
    bullet.velocity = {start_params.start_speed * std::cos(maths::radians(start_params.angle)),
                       start_params.start_speed * std::sin(maths::radians(start_params.angle)),
                        0};
}

Target Calculator::process_bullet_motion(double dt)
{
    const double dt_s = dt / 1000.0;
    const double mass_kg = bullet.mass / 1'000'000.0;
    const double k = drag_coefficient(bullet, environment, mass_kg);
    const maths::vec3 wind = environment.wind_vector();
    const double D = start_params.target_distance;

    std::cout << "dt_s: " << dt_s << " mass: " << mass_kg << " k: " << k << " wind: " << wind.z << std::endl;
    State state{bullet.coordinates, bullet.velocity};
    State prev = state;
    double t = 0;

    State d0 = derivatives(0, state, environment.g, k, mass_kg, wind);
    std::cout << "acc: " << d0.velocity.x << " " << d0.velocity.y << " "
          << d0.velocity.z << "\n";

   while (state.coordinates.y >= 0 && state.coordinates.x <= D)
    {
        prev = state;
        state = rk4_step(t, state, dt_s, environment.g, k, mass_kg, wind);
        t += dt_s;
        trajectory.push_back(state.coordinates);
    }

    bullet.coordinates = state.coordinates;
    bullet.velocity = state.velocity;

    maths::vec3 hit = state.coordinates;

    target.x = hit.z; // z вправо, в прицеле X положителен вправо
    target.y = hit.y;

    return target;
}