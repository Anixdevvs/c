#include <math.h>
#include <stdio.h>

#define MAX_POINTS 20
#define MAX_MATRIX_ORDER 10
#define MAX_ITERATIONS 100000
#define TOLERANCE 0.0001

static double root_function(double x)
{
    return x * x * x - x - 1.0;
}

static double derivative(double x)
{
    return 3.0 * x * x - 1.0;
}

static int read_double(const char *prompt, double *value)
{
    printf("%s", prompt);
    return scanf("%lf", value) == 1 && isfinite(*value);
}

static int read_int(const char *prompt, int *value)
{
    printf("%s", prompt);
    return scanf("%d", value) == 1;
}

static void bisection(void)
{
    double a, b, c, fa, fc;
    int iteration;

    if (!read_double("Enter two initial values: ", &a) ||
        scanf("%lf", &b) != 1 || !isfinite(b)) {
        printf("Invalid input.\n");
        return;
    }

    fa = root_function(a);
    if (fa == 0.0) {
        printf("Root = %.6f\n", a);
        return;
    }
    if (root_function(b) == 0.0) {
        printf("Root = %.6f\n", b);
        return;
    }
    if ((fa < 0.0) == (root_function(b) < 0.0)) {
        printf("Invalid interval: the function values must have opposite signs.\n");
        return;
    }

    for (iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        c = a + (b - a) / 2.0;
        fc = root_function(c);
        if (fabs(fc) <= TOLERANCE || fabs(b - a) <= TOLERANCE) {
            printf("Root = %.6f\n", c);
            return;
        }
        if ((fa < 0.0) != (fc < 0.0))
            b = c;
        else {
            a = c;
            fa = fc;
        }
    }
    printf("Bisection did not converge.\n");
}

static void newton_raphson(void)
{
    double x, next;
    int iteration;

    if (!read_double("Enter initial guess: ", &x)) {
        printf("Invalid input.\n");
        return;
    }

    for (iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        double slope = derivative(x);
        if (fabs(slope) < 1e-12) {
            printf("Derivative is zero; Newton-Raphson cannot continue.\n");
            return;
        }
        next = x - root_function(x) / slope;
        if (!isfinite(next)) {
            printf("Newton-Raphson diverged.\n");
            return;
        }
        if (fabs(next - x) <= TOLERANCE) {
            printf("Root = %.6f\n", next);
            return;
        }
        x = next;
    }
    printf("Newton-Raphson did not converge.\n");
}

static void secant(void)
{
    double x0, x1, x2;
    int iteration;

    if (!read_double("Enter two initial values: ", &x0) ||
        scanf("%lf", &x1) != 1 || !isfinite(x1)) {
        printf("Invalid input.\n");
        return;
    }

    for (iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        double f0 = root_function(x0);
        double f1 = root_function(x1);
        double denominator = f1 - f0;

        if (fabs(denominator) < 1e-12) {
            printf("Division by zero; secant method cannot continue.\n");
            return;
        }
        x2 = x1 - f1 * (x1 - x0) / denominator;
        if (!isfinite(x2)) {
            printf("Secant method diverged.\n");
            return;
        }
        if (fabs(root_function(x2)) <= TOLERANCE) {
            printf("Root = %.6f\n", x2);
            return;
        }
        x0 = x1;
        x1 = x2;
    }
    printf("Secant method did not converge.\n");
}

static int read_points(int *n, double x[MAX_POINTS], double y[MAX_POINTS])
{
    int i;

    if (!read_int("Enter number of data points: ", n) ||
        *n < 1 || *n > MAX_POINTS) {
        printf("Invalid number of data points (must be 1-%d).\n", MAX_POINTS);
        return 0;
    }
    printf("Enter x and y values:\n");
    for (i = 0; i < *n; i++) {
        if (scanf("%lf %lf", &x[i], &y[i]) != 2 ||
            !isfinite(x[i]) || !isfinite(y[i])) {
            printf("Invalid data point.\n");
            return 0;
        }
    }
    return 1;
}

static void lagrange_interpolation(void)
{
    double x[MAX_POINTS], y[MAX_POINTS], xp, result = 0.0;
    int n, i, j;

    if (!read_points(&n, x, y) ||
        !read_double("Enter interpolation point: ", &xp))
        return;

    for (i = 0; i < n; i++) {
        double term = y[i];
        for (j = 0; j < n; j++) {
            if (i != j) {
                double difference = x[i] - x[j];
                if (fabs(difference) < 1e-12) {
                    printf("The x values must be distinct.\n");
                    return;
                }
                term *= (xp - x[j]) / difference;
            }
        }
        result += term;
    }
    printf("Interpolated value = %.6f\n", result);
}

static void newton_divided_difference(void)
{
    double x[MAX_POINTS], y[MAX_POINTS][MAX_POINTS], xp, result, product = 1.0;
    int n, i, j;

    if (!read_int("Enter number of data points: ", &n) ||
        n < 1 || n > MAX_POINTS) {
        printf("Invalid number of data points (must be 1-%d).\n", MAX_POINTS);
        return;
    }
    printf("Enter x and y values:\n");
    for (i = 0; i < n; i++) {
        if (scanf("%lf %lf", &x[i], &y[i][0]) != 2 ||
            !isfinite(x[i]) || !isfinite(y[i][0])) {
            printf("Invalid data point.\n");
            return;
        }
    }
    for (j = 1; j < n; j++) {
        for (i = 0; i < n - j; i++) {
            double difference = x[i + j] - x[i];
            if (fabs(difference) < 1e-12) {
                printf("The x values must be distinct.\n");
                return;
            }
            y[i][j] = (y[i + 1][j - 1] - y[i][j - 1]) / difference;
        }
    }
    if (!read_double("Enter interpolation point: ", &xp))
        return;

    result = y[0][0];
    for (j = 1; j < n; j++) {
        product *= xp - x[j - 1];
        result += product * y[0][j];
    }
    printf("Interpolated value = %.6f\n", result);
}

static double reciprocal_one_plus_x(double x)
{
    return 1.0 / (1.0 + x);
}

static double reciprocal_one_plus_x_squared(double x)
{
    return 1.0 / (1.0 + x * x);
}

static void integrate(int rule)
{
    double a, b, h, sum, result;
    int n, i;

    if (!read_double("Enter lower and upper limits: ", &a) ||
        scanf("%lf", &b) != 1 || !isfinite(b) ||
        !read_int("Enter number of intervals: ", &n)) {
        printf("Invalid input.\n");
        return;
    }
    if (n <= 0 ||
        (rule == 2 && n % 2 != 0) ||
        (rule == 3 && n % 3 != 0)) {
        printf("Invalid number of intervals for this rule.\n");
        return;
    }

    h = (b - a) / n;
    sum = reciprocal_one_plus_x(a) + reciprocal_one_plus_x(b);
    for (i = 1; i < n; i++)
        sum += (rule == 1 ? 2.0 : (i % 2 == 0 ? 2.0 : 4.0)) *
               reciprocal_one_plus_x(a + i * h);
    if (rule == 1)
        result = h * sum / 2.0;
    else
        result = h * sum / 3.0;
    printf("Integration = %.6f\n", result);
}

static void simpson_three_eighths(void)
{
    double a, b, h, sum, result;
    int n, i;

    if (!read_double("Enter lower and upper limits: ", &a) ||
        scanf("%lf", &b) != 1 || !isfinite(b) ||
        !read_int("Enter number of intervals: ", &n)) {
        printf("Invalid input.\n");
        return;
    }
    if (n <= 0 || n % 3 != 0) {
        printf("Number of intervals must be positive and divisible by 3.\n");
        return;
    }

    h = (b - a) / n;
    sum = reciprocal_one_plus_x_squared(a) +
          reciprocal_one_plus_x_squared(b);
    for (i = 1; i < n; i++) {
        double weight = i % 3 == 0 ? 2.0 : 3.0;
        sum += weight * reciprocal_one_plus_x_squared(a + i * h);
    }
    result = 3.0 * h * sum / 8.0;
    printf("Integration = %.6f\n", result);
}

static void gauss_jordan_inverse(void)
{
    double a[MAX_MATRIX_ORDER][2 * MAX_MATRIX_ORDER];
    int n, i, j, k;

    if (!read_int("Enter order of matrix: ", &n) ||
        n <= 0 || n > MAX_MATRIX_ORDER) {
        printf("Invalid matrix order (must be 1-%d).\n", MAX_MATRIX_ORDER);
        return;
    }
    printf("Enter matrix elements:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (scanf("%lf", &a[i][j]) != 1 || !isfinite(a[i][j])) {
                printf("Invalid matrix element.\n");
                return;
            }
        }
        for (j = n; j < 2 * n; j++)
            a[i][j] = j - n == i ? 1.0 : 0.0;
    }

    for (i = 0; i < n; i++) {
        int pivot = i;
        for (k = i + 1; k < n; k++) {
            if (fabs(a[k][i]) > fabs(a[pivot][i]))
                pivot = k;
        }
        if (fabs(a[pivot][i]) < 1e-12) {
            printf("Inverse does not exist.\n");
            return;
        }
        if (pivot != i) {
            for (j = 0; j < 2 * n; j++) {
                double temp = a[i][j];
                a[i][j] = a[pivot][j];
                a[pivot][j] = temp;
            }
        }

        {
            double divisor = a[i][i];
            for (j = 0; j < 2 * n; j++)
                a[i][j] /= divisor;
        }
        for (k = 0; k < n; k++) {
            if (k != i) {
                double factor = a[k][i];
                for (j = 0; j < 2 * n; j++)
                    a[k][j] -= factor * a[i][j];
            }
        }
    }

    printf("Inverse Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = n; j < 2 * n; j++)
            printf("%10.4f ", a[i][j]);
        printf("\n");
    }
}

static double ode_function(double x, double y)
{
    return x + y;
}

static void runge_kutta_fourth_order(void)
{
    double x, y, h, xn;

    if (!read_double("Enter initial values of x and y: ", &x) ||
        scanf("%lf", &y) != 1 || !isfinite(y) ||
        !read_double("Enter step size: ", &h) ||
        !read_double("Enter final value of x: ", &xn)) {
        printf("Invalid input.\n");
        return;
    }
    if (h <= 0.0 || xn < x) {
        printf("Invalid input: step size must be positive and final x >= initial x.\n");
        return;
    }

    while (x < xn) {
        double step = xn - x < h ? xn - x : h;
        double k1, k2, k3, k4;
        if (x + step == x) {
            printf("Step size is too small to advance x.\n");
            return;
        }
        k1 = step * ode_function(x, y);
        k2 = step * ode_function(x + step / 2.0, y + k1 / 2.0);
        k3 = step * ode_function(x + step / 2.0, y + k2 / 2.0);
        k4 = step * ode_function(x + step, y + k3);
        y += (k1 + 2.0 * k2 + 2.0 * k3 + k4) / 6.0;
        x += step;
    }
    printf("Value of y = %.6f\n", y);
}

int main(void)
{
    int choice;

    printf("Numerical Methods\n"
           "1. Bisection Method\n"
           "2. Newton-Raphson Method\n"
           "3. Secant Method\n"
           "4. Lagrange Interpolation\n"
           "5. Newton Divided Difference\n"
           "6. Trapezoidal Rule\n"
           "7. Simpson's 1/3 Rule\n"
           "8. Simpson's 3/8 Rule\n"
           "9. Gauss-Jordan Matrix Inverse\n"
           "10. Fourth Order Runge-Kutta Method\n"
           "Choose a method (1-10): ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid choice.\n");
        return 1;
    }

    switch (choice) {
    case 1:
        bisection();
        break;
    case 2:
        newton_raphson();
        break;
    case 3:
        secant();
        break;
    case 4:
        lagrange_interpolation();
        break;
    case 5:
        newton_divided_difference();
        break;
    case 6:
        integrate(1);
        break;
    case 7:
        integrate(2);
        break;
    case 8:
        simpson_three_eighths();
        break;
    case 9:
        gauss_jordan_inverse();
        break;
    case 10:
        runge_kutta_fourth_order();
        break;
    default:
        printf("Invalid choice.\n");
        return 1;
    }
    return 0;
}
