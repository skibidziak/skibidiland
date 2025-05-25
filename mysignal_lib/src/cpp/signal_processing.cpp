// src/cpp/signal_processing.cpp
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <cmath>
#include <vector>
#include <complex>

namespace py = pybind11;
using namespace std;

vector<double> generate_sin(double freq, double sample_rate, double duration) {
    vector<double> signal;
    int N = static_cast<int>(sample_rate * duration);
    signal.reserve(N);
    for (int n = 0; n < N; ++n) {
        signal.push_back(sin(2 * M_PI * freq * n / sample_rate));
    }
    return signal;
}

vector<double> generate_cos(double freq, double sample_rate, double duration) {
    vector<double> signal;
    int N = static_cast<int>(sample_rate * duration);
    signal.reserve(N);
    for (int n = 0; n < N; ++n) {
        signal.push_back(cos(2 * M_PI * freq * n / sample_rate));
    }
    return signal;
}

vector<double> generate_square(double freq, double sample_rate, double duration) {
    vector<double> signal;
    int N = static_cast<int>(sample_rate * duration);
    signal.reserve(N);
    for (int n = 0; n < N; ++n) {
        signal.push_back(sin(2 * M_PI * freq * n / sample_rate) >= 0 ? 1.0 : -1.0);
    }
    return signal;
}

vector<double> generate_sawtooth(double freq, double sample_rate, double duration) {
    vector<double> signal;
    int N = static_cast<int>(sample_rate * duration);
    signal.reserve(N);
    for (int n = 0; n < N; ++n) {
        signal.push_back(2.0 * (n * freq / sample_rate - floor(0.5 + n * freq / sample_rate)));
    }
    return signal;
}

vector<complex<double>> dft(const vector<double>& input) {
    int N = input.size();
    vector<complex<double>> output(N);
    for (int k = 0; k < N; ++k) {
        complex<double> sum = 0;
        for (int n = 0; n < N; ++n) {
            double angle = -2 * M_PI * k * n / N;
            sum += input[n] * exp(complex<double>(0, angle));
        }
        output[k] = sum;
    }
    return output;
}

vector<double> idft(const vector<complex<double>>& spectrum) {
    int N = spectrum.size();
    vector<double> output(N);
    for (int n = 0; n < N; ++n) {
        complex<double> sum = 0;
        for (int k = 0; k < N; ++k) {
            double angle = 2 * M_PI * k * n / N;
            sum += spectrum[k] * exp(complex<double>(0, angle));
        }
        output[n] = real(sum) / N;
    }
    return output;
}

vector<double> low_pass_filter(const vector<double>& input, double alpha) {
    vector<double> output;
    output.reserve(input.size());
    double y = input[0];
    output.push_back(y);
    for (size_t i = 1; i < input.size(); ++i) {
        y = alpha * input[i] + (1 - alpha) * y;
        output.push_back(y);
    }
    return output;
}

vector<vector<double>> gaussian_blur_2d(const vector<vector<double>>& input) {
    const int kernel_size = 3;
    const double sigma = 1.0;
    vector<vector<double>> output = input;
    int height = input.size(), width = input[0].size();
    double kernel[kernel_size][kernel_size];

    double sum = 0.0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            double val = exp(-(i * i + j * j) / (2 * sigma * sigma));
            kernel[i + 1][j + 1] = val;
            sum += val;
        }
    }
    for (int i = 0; i < kernel_size; ++i)
        for (int j = 0; j < kernel_size; ++j)
            kernel[i][j] /= sum;

    for (int i = 1; i < height - 1; ++i) {
        for (int j = 1; j < width - 1; ++j) {
            double val = 0.0;
            for (int ki = 0; ki < kernel_size; ++ki) {
                for (int kj = 0; kj < kernel_size; ++kj) {
                    int ii = i + ki - 1;
                    int jj = j + kj - 1;
                    val += input[ii][jj] * kernel[ki][kj];
                }
            }
            output[i][j] = val;
        }
    }
    return output;
}

PYBIND11_MODULE(signal, m) {
    m.def("generate_sin", &generate_sin, "Generate sine wave",
        py::arg("freq"), py::arg("sample_rate"), py::arg("duration"));
    m.def("generate_cos", &generate_cos, "Generate cosine wave",
        py::arg("freq"), py::arg("sample_rate"), py::arg("duration"));
    m.def("generate_square", &generate_square, "Generate square wave",
        py::arg("freq"), py::arg("sample_rate"), py::arg("duration"));
    m.def("generate_sawtooth", &generate_sawtooth, "Generate sawtooth wave",
        py::arg("freq"), py::arg("sample_rate"), py::arg("duration"));
    m.def("dft", &dft, "Discrete Fourier Transform");
    m.def("idft", &idft, "Inverse DFT");
    m.def("low_pass_filter", &low_pass_filter, "Simple low-pass filter",
        py::arg("signal"), py::arg("alpha"));
    m.def("gaussian_blur_2d", &gaussian_blur_2d, "2D Gaussian blur",
        py::arg("matrix"));
}
