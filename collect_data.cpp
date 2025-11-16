#include <iostream>
#include <fstream>
#include <random>
#include <cmath>
#include <vector>

using namespace std;

bool inside(double x, double y,
            double cx, double cy, double r)
{
    double dx = x - cx;
    double dy = y - cy;
    return dx*dx + dy*dy <= r*r;
}

double exact_area()
{
    return 0.25 * M_PI + 1.25 * asin(0.8) - 1.0;
}


double run_experiment(int N,
                      double xmin, double xmax,
                      double ymin, double ymax,
                      mt19937 &rng)
{
    uniform_real_distribution<double> distX(xmin, xmax);
    uniform_real_distribution<double> distY(ymin, ymax);

    int M = 0;

    for(int i = 0; i < N; i++)
    {
        double x = distX(rng);
        double y = distY(rng);

        bool c1 = inside(x, y, 1.0,   1.0,   1.0);
        bool c2 = inside(x, y, 1.5,   2.0,   sqrt(5.0)/2.0);
        bool c3 = inside(x, y, 2.0,   1.5,   sqrt(5.0)/2.0);

        if (c1 && c2 && c3)
            M++;
    }

    double area_rect = (xmax - xmin) * (ymax - ymin);
    return (double)M / N * area_rect;
}


int main()
{
    double S_exact = exact_area();

    ofstream out_wide("wide.csv");
    ofstream out_narrow("narrow.csv");

    out_wide << "N,mean_area,relative_error\n";
    out_narrow << "N,mean_area,relative_error\n";


    mt19937 rng(123456);

    double wide_xmin = 0.0, wide_xmax = 3.0;
    double wide_ymin = 0.0, wide_ymax = 2.0;

    double narrow_xmin = 1.0, narrow_xmax = 2.0;
    double narrow_ymin = 1.0, narrow_ymax = 2.0;

    const int R = 20;

    for (int N = 100; N <= 100000; N += 500)
    {

        double sumW = 0;
        for (int r = 0; r < R; r++)
            sumW += run_experiment(N, wide_xmin, wide_xmax, wide_ymin, wide_ymax, rng);

        double meanW = sumW / R;
        double errW = fabs(meanW - S_exact) / S_exact;

        out_wide << N << "," << meanW << "," << errW << "\n";

        double sumN = 0;
        for (int r = 0; r < R; r++)
            sumN += run_experiment(N, narrow_xmin, narrow_xmax, narrow_ymin, narrow_ymax, rng);

        double meanN = sumN / R;
        double errN = fabs(meanN - S_exact) / S_exact;

        out_narrow << N << "," << meanN << "," << errN << "\n";
    }

    cout << "Data collection completed.\n";
    cout << "Files saved: wide.csv, narrow.csv\n";
    return 0;
}
