#include <vector>
#include <string>
#include <matplot/matplot.h>

using namespace matplot;

void visualize_signal(const std::vector<double>& signal, const std::string& title) {
    figure(true);
    plot(signal);
    title(title);
    xlabel("Sample");
    ylabel("Amplitude");
    grid(on);
    show();
}
