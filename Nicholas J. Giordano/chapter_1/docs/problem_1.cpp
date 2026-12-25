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

constexpr double gravity = 9.8;
constexpr double final_time = 10.0;
constexpr std::array<int, 4> step_counts = {10, 20, 50, 100};

int free_fall_derivative(double, const double[], double derivative[],
                         void* parameters) {
    const auto* g = static_cast<const double*>(parameters);
    derivative[0] = -*g;
    return GSL_SUCCESS;
}

std::string data_filename(std::size_t index) {
    return "problem_1_dt_" + std::to_string(index + 1) + ".dat";
}

bool write_gnuplot_script() {
    std::ofstream script("problem_1.gnuplot");
    if (!script) {
        std::cerr << "Error: could not create problem_1.gnuplot\n";
        return false;
    }

    script << "set terminal pngcairo size 1200, 800\n"
           << "set output 'problem_1.png'\n"
           << "set multiplot layout 2, 2 title 'Free fall: Euler method vs. exact solution'\n"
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
        std::cerr << "Error: could not write problem_1.gnuplot\n";
        return false;
    }
    return true;
}

}  // namespace

int main() {
    gsl_set_error_handler_off();

    double g = gravity;
    gsl_odeiv2_system system = {free_fall_derivative, nullptr, 1, &g};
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
        double velocity[] = {0.0};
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
            const double exact_velocity = -gravity * time;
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

        std::cout << "dt = " << dt << " s: v(10 s) = " << velocity[0]
                  << " m/s, exact = " << -gravity * final_time
                  << " m/s, maximum absolute error = "
                  << maximum_absolute_error << " m/s\n";
    }

    if (!write_gnuplot_script()) {
        return 1;
    }
    std::cout << "Wrote data files and problem_1.gnuplot. "
              << "Run 'gnuplot problem_1.gnuplot' to create problem_1.png.\n";
    return 0;
}
