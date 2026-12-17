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

struct GrowthParameters {
    double a;
    double b;
};

struct GrowthModel {
    double b;
    const char* label;
};

constexpr double growth_rate = 10.0;
constexpr double initial_population = 1.0;
constexpr double final_time = 1.0;
constexpr std::array<int, 4> step_counts = {10, 20, 50, 100};
constexpr std::array<GrowthModel, 2> models = {
    GrowthModel{0.0, "b0"},
    GrowthModel{3.0, "b3"}};

int population_derivative(double, const double population[],
                          double derivative[], void* parameters) {
    const auto* growth = static_cast<const GrowthParameters*>(parameters);
    derivative[0] =
        growth->a * population[0] - growth->b * population[0] * population[0];
    return GSL_SUCCESS;
}

double exact_population(double time, double b) {
    if (b == 0.0) {
        return initial_population * std::exp(growth_rate * time);
    }

    const double carrying_capacity = growth_rate / b;
    return carrying_capacity /
           (1.0 + (carrying_capacity / initial_population - 1.0) *
                      std::exp(-growth_rate * time));
}

std::string data_filename(const GrowthModel& model, std::size_t index) {
    return "problem_6_" + std::string(model.label) + "_dt_" +
           std::to_string(index + 1) + ".dat";
}

bool write_gnuplot_script() {
    std::ofstream script("problem_6.gnuplot");
    if (!script) {
        std::cerr << "Error: could not create problem_6.gnuplot\n";
        return false;
    }

    script << "set terminal pngcairo size 1400, 650\n"
           << "set output 'problem_6.png'\n"
           << "set multiplot layout 1, 2 title 'Population growth: Euler method vs. exact solution'\n"
           << "set xlabel 'Time (s)'\n"
           << "set ylabel 'Population'\n"
           << "set grid\n";

    for (const auto& model : models) {
        script << "set title 'a = 10, b = " << std::fixed
               << std::setprecision(0) << model.b << "'\n"
               << "plot ";
        for (std::size_t i = 0; i < step_counts.size(); ++i) {
            const double dt = final_time / step_counts[i];
            script << "'" << data_filename(model, i)
                   << "' using 1:2 with linespoints title 'Euler dt = "
                   << std::setprecision(2) << dt << " s', ";
        }
        script << "'" << data_filename(model, step_counts.size() - 1)
               << "' using 1:3 with lines dashtype 2 title 'Exact'\n";
    }

    script << "unset multiplot\n"
           << "unset output\n";
    if (!script) {
        std::cerr << "Error: could not write problem_6.gnuplot\n";
        return false;
    }
    return true;
}

}  // namespace

int main() {
    gsl_set_error_handler_off();

    using StepPtr =
        std::unique_ptr<gsl_odeiv2_step, decltype(&gsl_odeiv2_step_free)>;

    for (const auto& model : models) {
        GrowthParameters growth = {growth_rate, model.b};
        gsl_odeiv2_system system = {population_derivative, nullptr, 1, &growth};

        for (std::size_t i = 0; i < step_counts.size(); ++i) {
            const int number_of_steps = step_counts[i];
            const double dt = final_time / number_of_steps;
            StepPtr stepper(gsl_odeiv2_step_alloc(gsl_odeiv2_step_euler, 1),
                            gsl_odeiv2_step_free);
            if (!stepper) {
                std::cerr << "Error: could not allocate the GSL Euler stepper\n";
                return 1;
            }

            const std::string filename = data_filename(model, i);
            std::ofstream data(filename);
            if (!data) {
                std::cerr << "Error: could not create " << filename << '\n';
                return 1;
            }
            data << "# time_s numerical_population exact_population error\n"
                 << std::scientific << std::setprecision(12);

            double time = 0.0;
            double population[] = {initial_population};
            data << time << '\t' << population[0] << '\t' << population[0]
                 << "\t0\n";
            double maximum_absolute_error = 0.0;

            for (int step = 1; step <= number_of_steps; ++step) {
                double estimated_error[1];
                const int status = gsl_odeiv2_step_apply(
                    stepper.get(), time, dt, population, estimated_error,
                    nullptr, nullptr, &system);
                if (status != GSL_SUCCESS) {
                    std::cerr << "Error: GSL Euler step failed: "
                              << gsl_strerror(status) << '\n';
                    return 1;
                }

                time = step * dt;
                const double exact = exact_population(time, model.b);
                const double error = population[0] - exact;
                maximum_absolute_error =
                    std::max(maximum_absolute_error, std::abs(error));
                data << time << '\t' << population[0] << '\t' << exact << '\t'
                     << error << '\n';
            }

            if (!data) {
                std::cerr << "Error: failed while writing " << filename << '\n';
                return 1;
            }

            std::cout << "b = " << model.b << ", dt = " << dt
                      << " s: N(1 s) = " << population[0]
                      << ", exact = " << exact_population(final_time, model.b)
                      << ", maximum absolute error = "
                      << maximum_absolute_error << '\n';
        }
    }

    if (!write_gnuplot_script()) {
        return 1;
    }
    std::cout << "Wrote data files and problem_6.gnuplot. "
              << "Run 'gnuplot problem_6.gnuplot' to create problem_6.png.\n";
    return 0;
}
