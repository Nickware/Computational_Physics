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

constexpr double initial_velocity = 40.0;
constexpr double initial_position = 0.0;
constexpr double final_time = 10.0;
constexpr std::array<int, 4> step_counts = {10, 20, 50, 100};

int constant_velocity_derivative(double, const double[], double derivative[],
                                 void* parameters) {
    const auto* velocity = static_cast<const double*>(parameters);
    derivative[0] = *velocity;
    return GSL_SUCCESS;
}

std::string data_filename(std::size_t index) {
    return "problem_2_dt_" + std::to_string(index + 1) + ".dat";
}

bool write_gnuplot_script() {
    std::ofstream script("problem_2.gnuplot");
    if (!script) {
        std::cerr << "Error: could not create problem_2.gnuplot\n";
        return false;
    }

    script << "set terminal pngcairo size 1200, 800\n"
           << "set output 'problem_2.png'\n"
           << "set multiplot layout 2, 2 title 'Constant velocity: Euler method vs. exact solution'\n"
           << "set xlabel 'Time (s)'\n"
           << "set ylabel 'Position (m)'\n"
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
        std::cerr << "Error: could not write problem_2.gnuplot\n";
        return false;
    }
    return true;
}

}  // namespace

int main() {
    gsl_set_error_handler_off();

    double velocity_parameter = initial_velocity;
    gsl_odeiv2_system system = {constant_velocity_derivative, nullptr, 1,
                                &velocity_parameter};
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
        data << "# time_s numerical_position_m exact_position_m error_m\n"
             << std::scientific << std::setprecision(12);

        double time = 0.0;
        double position[] = {initial_position};
        data << time << '\t' << position[0] << '\t' << position[0]
             << "\t0\n";

        double maximum_absolute_error = 0.0;
        for (int step = 1; step <= number_of_steps; ++step) {
            double estimated_error[1];
            const int status = gsl_odeiv2_step_apply(
                stepper.get(), time, dt, position, estimated_error, nullptr,
                nullptr, &system);
            if (status != GSL_SUCCESS) {
                std::cerr << "Error: GSL Euler step failed: "
                          << gsl_strerror(status) << '\n';
                return 1;
            }

            time = step * dt;
            const double exact_position =
                initial_position + initial_velocity * time;
            const double error = position[0] - exact_position;
            maximum_absolute_error =
                std::max(maximum_absolute_error, std::abs(error));
            data << time << '\t' << position[0] << '\t' << exact_position
                 << '\t' << error << '\n';
        }

        if (!data) {
            std::cerr << "Error: failed while writing " << data_filename(i)
                      << '\n';
            return 1;
        }

        std::cout << "dt = " << dt << " s: x(10 s) = " << position[0]
                  << " m, exact = "
                  << initial_position + initial_velocity * final_time
                  << " m, maximum absolute error = "
                  << maximum_absolute_error << " m\n";
    }

    if (!write_gnuplot_script()) {
        return 1;
    }
    std::cout << "Wrote data files and problem_2.gnuplot. "
              << "Run 'gnuplot problem_2.gnuplot' to create problem_2.png.\n";
    return 0;
}
