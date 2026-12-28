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

struct InitialCondition {
    double na;
    double nb;
};

constexpr double tau = 1.0;
constexpr double final_time = 10.0;
constexpr double dt = 0.01;
constexpr int number_of_steps = static_cast<int>(final_time / dt);
constexpr std::array<InitialCondition, 3> initial_conditions = {
    InitialCondition{100.0, 0.0},
    InitialCondition{0.0, 100.0},
    InitialCondition{50.0, 50.0}};

int exchange_derivatives(double, const double populations[],
                         double derivatives[], void* parameters) {
    const auto* time_constant = static_cast<const double*>(parameters);
    derivatives[0] = (-populations[0] + populations[1]) / *time_constant;
    derivatives[1] = (populations[0] - populations[1]) / *time_constant;
    return GSL_SUCCESS;
}

void exact_populations(double time, const InitialCondition& initial,
                       double& exact_na, double& exact_nb) {
    const double total = initial.na + initial.nb;
    const double difference =
        (initial.na - initial.nb) * std::exp(-2.0 * time / tau);
    exact_na = 0.5 * (total + difference);
    exact_nb = 0.5 * (total - difference);
}

std::string data_filename(std::size_t index) {
    return "problem_5_initial_" + std::to_string(index + 1) + ".dat";
}

bool write_gnuplot_script() {
    std::ofstream script("problem_5.gnuplot");
    if (!script) {
        std::cerr << "Error: could not create problem_5.gnuplot\n";
        return false;
    }

    script << "set terminal pngcairo size 1800, 700\n"
           << "set output 'problem_5.png'\n"
           << "set multiplot layout 1, 3 title 'Reversible population exchange: Euler vs. exact solution'\n"
           << "set xlabel 'Time (s)'\n"
           << "set ylabel 'Population'\n"
           << "set grid\n";

    for (std::size_t i = 0; i < initial_conditions.size(); ++i) {
        const auto& initial = initial_conditions[i];
        script << "set title 'Initial: N_A = " << std::fixed
               << std::setprecision(0) << initial.na << ", N_B = "
               << initial.nb << "'\n"
               << "plot '" << data_filename(i)
               << "' using 1:2 with lines title 'N_A Euler', "
               << "'' using 1:4 with lines dashtype 2 title 'N_A exact', "
               << "'' using 1:3 with lines title 'N_B Euler', "
               << "'' using 1:5 with lines dashtype 2 title 'N_B exact'\n";
    }

    script << "unset multiplot\n"
           << "unset output\n";
    if (!script) {
        std::cerr << "Error: could not write problem_5.gnuplot\n";
        return false;
    }
    return true;
}

}  // namespace

int main() {
    gsl_set_error_handler_off();

    double time_constant = tau;
    gsl_odeiv2_system system = {exchange_derivatives, nullptr, 2,
                                &time_constant};
    using StepPtr =
        std::unique_ptr<gsl_odeiv2_step, decltype(&gsl_odeiv2_step_free)>;

    for (std::size_t i = 0; i < initial_conditions.size(); ++i) {
        const auto& initial = initial_conditions[i];
        StepPtr stepper(gsl_odeiv2_step_alloc(gsl_odeiv2_step_euler, 2),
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
        data << "# time_s NA_euler NB_euler NA_exact NB_exact total_euler\n"
             << std::scientific << std::setprecision(12);

        double time = 0.0;
        double populations[] = {initial.na, initial.nb};
        data << time << '\t' << populations[0] << '\t' << populations[1]
             << '\t' << populations[0] << '\t' << populations[1] << '\t'
             << populations[0] + populations[1] << '\n';

        double maximum_na_error = 0.0;
        double maximum_nb_error = 0.0;
        double maximum_total_error = 0.0;
        const double initial_total = initial.na + initial.nb;

        for (int step = 1; step <= number_of_steps; ++step) {
            double estimated_error[2];
            const int status = gsl_odeiv2_step_apply(
                stepper.get(), time, dt, populations, estimated_error, nullptr,
                nullptr, &system);
            if (status != GSL_SUCCESS) {
                std::cerr << "Error: GSL Euler step failed: "
                          << gsl_strerror(status) << '\n';
                return 1;
            }

            time = step * dt;
            double exact_na = 0.0;
            double exact_nb = 0.0;
            exact_populations(time, initial, exact_na, exact_nb);
            const double na_error = populations[0] - exact_na;
            const double nb_error = populations[1] - exact_nb;
            const double total_error =
                populations[0] + populations[1] - initial_total;
            maximum_na_error =
                std::max(maximum_na_error, std::abs(na_error));
            maximum_nb_error =
                std::max(maximum_nb_error, std::abs(nb_error));
            maximum_total_error =
                std::max(maximum_total_error, std::abs(total_error));

            data << time << '\t' << populations[0] << '\t' << populations[1]
                 << '\t' << exact_na << '\t' << exact_nb << '\t'
                 << populations[0] + populations[1] << '\n';
        }

        if (!data) {
            std::cerr << "Error: failed while writing " << data_filename(i)
                      << '\n';
            return 1;
        }

        std::cout << "Initial (N_A, N_B) = (" << initial.na << ", "
                  << initial.nb << "): final = (" << populations[0] << ", "
                  << populations[1] << "), steady state = ("
                  << initial_total / 2.0 << ", " << initial_total / 2.0
                  << "), max errors = (" << maximum_na_error << ", "
                  << maximum_nb_error << "), max total drift = "
                  << maximum_total_error << '\n';
    }

    if (!write_gnuplot_script()) {
        return 1;
    }
    std::cout << "Wrote data files and problem_5.gnuplot. "
              << "Run 'gnuplot problem_5.gnuplot' to create problem_5.png.\n";
    return 0;
}
