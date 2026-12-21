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

struct DecayParameters {
    double tau_a;
    double tau_b;
};

constexpr double initial_na = 100.0;
constexpr double initial_nb = 0.0;
constexpr double tau_b = 1.0;
constexpr double final_time = 10.0;
constexpr double dt = 0.01;
constexpr int number_of_steps = 1000;
constexpr std::array<double, 3> decay_ratios = {0.5, 1.0, 2.0};

int decay_derivatives(double, const double populations[], double derivatives[],
                      void* parameters) {
    const auto* decay = static_cast<const DecayParameters*>(parameters);
    derivatives[0] = -populations[0] / decay->tau_a;
    derivatives[1] =
        populations[0] / decay->tau_a - populations[1] / decay->tau_b;
    return GSL_SUCCESS;
}

void exact_populations(double time, const DecayParameters& decay,
                       double& exact_na, double& exact_nb) {
    exact_na = initial_na * std::exp(-time / decay.tau_a);
    if (decay.tau_a == decay.tau_b) {
        exact_nb =
            initial_na * (time / decay.tau_a) * std::exp(-time / decay.tau_a);
        return;
    }

    exact_nb =
        initial_na * decay.tau_b / (decay.tau_a - decay.tau_b) *
        (std::exp(-time / decay.tau_a) -
         std::exp(-time / decay.tau_b));
}

std::string data_filename(std::size_t index) {
    return "problem_4_ratio_" + std::to_string(index + 1) + ".dat";
}

bool write_gnuplot_script() {
    std::ofstream script("problem_4.gnuplot");
    if (!script) {
        std::cerr << "Error: could not create problem_4.gnuplot\n";
        return false;
    }

    script << "set terminal pngcairo size 1800, 700\n"
           << "set output 'problem_4.png'\n"
           << "set multiplot layout 1, 3 title 'Radioactive decay chain: Euler vs. exact solution'\n"
           << "set xlabel 'Time (s)'\n"
           << "set ylabel 'Number of nuclei'\n"
           << "set grid\n";

    for (std::size_t i = 0; i < decay_ratios.size(); ++i) {
        script << "set title 'tau_A / tau_B = " << std::fixed
               << std::setprecision(1) << decay_ratios[i] << "'\n"
               << "plot '" << data_filename(i)
               << "' using 1:2 with lines title 'N_A Euler', "
               << "'' using 1:4 with lines dashtype 2 title 'N_A exact', "
               << "'' using 1:3 with lines title 'N_B Euler', "
               << "'' using 1:5 with lines dashtype 2 title 'N_B exact'\n";
    }

    script << "unset multiplot\n"
           << "unset output\n";
    if (!script) {
        std::cerr << "Error: could not write problem_4.gnuplot\n";
        return false;
    }
    return true;
}

}  // namespace

int main() {
    gsl_set_error_handler_off();

    using StepPtr =
        std::unique_ptr<gsl_odeiv2_step, decltype(&gsl_odeiv2_step_free)>;

    for (std::size_t i = 0; i < decay_ratios.size(); ++i) {
        DecayParameters decay = {decay_ratios[i] * tau_b, tau_b};
        gsl_odeiv2_system system = {decay_derivatives, nullptr, 2, &decay};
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
        data << "# time_s NA_euler NB_euler NA_exact NB_exact "
                "NA_error NB_error\n"
             << std::scientific << std::setprecision(12);

        double time = 0.0;
        double populations[] = {initial_na, initial_nb};
        data << time << '\t' << populations[0] << '\t' << populations[1]
             << '\t' << populations[0] << '\t' << populations[1]
             << "\t0\t0\n";

        double maximum_na_error = 0.0;
        double maximum_nb_error = 0.0;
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
            exact_populations(time, decay, exact_na, exact_nb);
            const double na_error = populations[0] - exact_na;
            const double nb_error = populations[1] - exact_nb;
            maximum_na_error =
                std::max(maximum_na_error, std::abs(na_error));
            maximum_nb_error =
                std::max(maximum_nb_error, std::abs(nb_error));
            data << time << '\t' << populations[0] << '\t' << populations[1]
                 << '\t' << exact_na << '\t' << exact_nb << '\t' << na_error
                 << '\t' << nb_error << '\n';
        }

        if (!data) {
            std::cerr << "Error: failed while writing " << data_filename(i)
                      << '\n';
            return 1;
        }

        std::cout << "tau_A / tau_B = " << decay_ratios[i]
                  << ": N_A(10 s) = " << populations[0]
                  << ", N_B(10 s) = " << populations[1]
                  << ", max errors = (" << maximum_na_error << ", "
                  << maximum_nb_error << ") nuclei\n";
    }

    if (!write_gnuplot_script()) {
        return 1;
    }
    std::cout << "Wrote data files and problem_4.gnuplot. "
              << "Run 'gnuplot problem_4.gnuplot' to create problem_4.png.\n";
    return 0;
}
