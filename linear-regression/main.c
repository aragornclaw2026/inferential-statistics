#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
   Simple linear regression in C using a well-known study-hours vs exam-scores dataset.
   Model: y = b0 + b1*x
*/

typedef struct {
    double x;
    double y;
} DataPoint;

void compute_regression(const DataPoint *data, int n, double *slope, double *intercept, double *r_squared) {
    double sum_x = 0.0, sum_y = 0.0;
    double sum_xy = 0.0, sum_x2 = 0.0;

    for (int i = 0; i < n; i++) {
        sum_x += data[i].x;
        sum_y += data[i].y;
        sum_xy += data[i].x * data[i].y;
        sum_x2 += data[i].x * data[i].x;
    }

    double mean_x = sum_x / n;
    double mean_y = sum_y / n;

    *slope = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);
    *intercept = mean_y - (*slope * mean_x);

    double ss_tot = 0.0;
    double ss_res = 0.0;

    for (int i = 0; i < n; i++) {
        double y_pred = *intercept + (*slope * data[i].x);
        ss_tot += pow(data[i].y - mean_y, 2);
        ss_res += pow(data[i].y - y_pred, 2);
    }

    *r_squared = 1.0 - (ss_res / ss_tot);
}

int main(void) {
    DataPoint data[] = {
        {2.5, 21}, {5.1, 47}, {3.2, 27}, {8.5, 75}, {3.5, 30},
        {1.5, 20}, {9.2, 88}, {5.5, 60}, {8.3, 81}, {2.7, 25},
        {7.7, 85}, {5.9, 62}, {4.5, 41}, {3.3, 42}, {1.1, 17},
        {8.9, 95}, {2.5, 30}, {1.9, 24}, {6.1, 67}, {7.4, 69},
        {2.7, 30}, {4.8, 54}, {3.8, 35}, {6.9, 76}, {7.8, 86}
    };

    int n = (int)(sizeof(data) / sizeof(data[0]));
    double slope, intercept, r_squared;

    compute_regression(data, n, &slope, &intercept, &r_squared);

    printf("Simple Linear Regression in C\n");
    printf("================================\n");
    printf("Dataset: Study Hours vs Exam Scores\n");
    printf("Observations: %d\n\n", n);

    printf("Regression equation:\n");
    printf("score = %.4f + %.4f * hours\n\n", intercept, slope);

    printf("Model quality:\n");
    printf("R^2 = %.4f\n\n", r_squared);

    printf("Sample predictions:\n");
    double hours_to_predict[] = {2.0, 4.0, 6.0, 8.0, 10.0};
    int m = (int)(sizeof(hours_to_predict) / sizeof(hours_to_predict[0]));
    for (int i = 0; i < m; i++) {
        double prediction = intercept + slope * hours_to_predict[i];
        printf("For %.1f study hours -> predicted score = %.2f\n", hours_to_predict[i], prediction);
    }

    return 0;
}
