#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

#include <gsl/gsl_errno.h>
#include <gsl/gsl_odeiv2.h>

namespace {

struct DragParameters {
    double acceleration;
    double drag_coefficient;
};

constexpr double acceleration = 10.0;
constexpr double drag_coefficient = 1.0;
constexpr double initial_velocity = 0.0;
constexpr double final_time = 10.0;
constexpr std::array<int, 4> step_counts = {10, 20, 50, 100};

int velocity_derivative(double, const double velocity[], double derivative[],
                        void* parameters) {
    const auto* drag = static_cast<const DragParameters*>(parameters);
    derivative[0] =
        drag->acceleration - drag->drag_coefficient * velocity[0];
    return GSL_SUCCESS;
}

std::string data_filename(std::size_t index) {
    return "problem_3_dt_" + std::to_string(index + 1) + ".dat";
}

bool write_gnuplot_script() {
    std::ofstream script("problem_3.gnuplot");
    if (!script) {
        std::cerr << "Error: could not create problem_3.gnuplot\n";
        return false;
    }

    script << "set terminal pngcairo size 1200, 800\n"
           << "set output 'problem_3.png'\n"
           << "set multiplot layout 2, 2 title 'Velocity-dependent drag: Euler vs. exact solution'\n"
           << "set xlabel 'Time (s)'\n"
           << "set ylabel 'Velocity (m/s)'\n"
           << "set grid\n";

    for (std::size_t i = 0; i < step_counts.size(); ++i) {
        const double dt = final_time / step_counts[i];
        script << "set title 'dt = " << std::fixed << std::setprecision(2)
               << dt << " s'\n"
               << "plot '" << data_filename(i)
               << "' using 1:2 with linespoints title 'Euler', "
               << "'' using 1:3 with lines dashtype 2 title 'Exact'\n";
    }

    script << "unset multiplot\n"
           << "unset output\n";
    if (!script) {
        std::cerr << "Error: could not write problem_3.gnuplot\n";
        return false;
    }
    return true;
}

}  // namespace

int main() {
    gsl_set_error_handler_off();

    DragParameters drag = {acceleration, drag_coefficient};
    gsl_odeiv2_system system = {velocity_derivative, nullptr, 1, &drag};
    using StepPtr =
        std::unique_ptr<gsl_odeiv2_step, decltype(&gsl_odeiv2_step_free)>;

    for (std::size_t i = 0; i < step_counts.size(); ++i) {
        const int number_of_steps = step_counts[i];
        const double dt = final_time / number_of_steps;
        StepPtr stepper(gsl_odeiv2_step_alloc(gsl_odeiv2_step_euler, 1),
                        gsl_odeiv2_step_free);
        if (!stepper) {
            std::cerr << "Error: could not allocate the GSL Euler stepper\n";
            return 1;
        }

        std::ofstream data(data_filename(i));
        if (!data) {
            std::cerr << "Error: could not create " << data_filename(i)
                      << '\n';
            return 1;
        }
        data << "# time_s numerical_velocity_m_s exact_velocity_m_s error_m_s\n"
             << std::scientific << std::setprecision(12);

        double time = 0.0;
        double velocity[] = {initial_velocity};
        data << time << '\t' << velocity[0] << '\t' << velocity[0]
             << "\t0\n";

        double maximum_absolute_error = 0.0;
        for (int step = 1; step <= number_of_steps; ++step) {
            double estimated_error[1];
            const int status = gsl_odeiv2_step_apply(
                stepper.get(), time, dt, velocity, estimated_error, nullptr,
                nullptr, &system);
            if (status != GSL_SUCCESS) {
                std::cerr << "Error: GSL Euler step failed: "
                          << gsl_strerror(status) << '\n';
                return 1;
            }

            time = step * dt;
            const double exact_velocity =
                acceleration / drag_coefficient *
                (1.0 - std::exp(-drag_coefficient * time));
            const double error = velocity[0] - exact_velocity;
            maximum_absolute_error =
                std::max(maximum_absolute_error, std::abs(error));
            data << time << '\t' << velocity[0] << '\t' << exact_velocity
                 << '\t' << error << '\n';
        }

        if (!data) {
            std::cerr << "Error: failed while writing " << data_filename(i)
                      << '\n';
            return 1;
        }

        const double terminal_velocity = acceleration / drag_coefficient;
        std::cout << "dt = " << dt << " s: v(10 s) = " << velocity[0]
                  << " m/s, exact = "
                  << terminal_velocity *
                         (1.0 - std::exp(-drag_coefficient * final_time))
                  << " m/s, terminal = " << terminal_velocity
                  << " m/s, maximum absolute error = "
                  << maximum_absolute_error << " m/s\n";
    }

    if (!write_gnuplot_script()) {
        return 1;
    }
    std::cout << "Wrote data files and problem_3.gnuplot. "
              << "Run 'gnuplot problem_3.gnuplot' to create problem_3.png.\n";
    return 0;
}
