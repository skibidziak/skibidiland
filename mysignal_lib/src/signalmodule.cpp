#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "signal_processing.hpp"
#include "visualizer.hpp"
namespace py = pybind11;

PYBIND11_MODULE(signal, m) {
    m.def("generate_sin", &generate_sin, "Generate sine wave",
        py::arg("freq"), py::arg("sample_rate"), py::arg("duration"));
    m.def("dft", &dft, "Discrete Fourier Transform");
    m.def("idft", &idft, "Inverse Discrete Fourier Transform");
    m.def("visualize_signal", &visualize_signal, "Visualize 1D signal",
        py::arg("signal"), py::arg("title") = "Signal");
}
