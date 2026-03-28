# Linear Regression in C

A simple inferential statistics example implemented in C using ordinary least squares (OLS).

## Dataset

This project uses a small, well-known educational dataset relating **study hours** to **exam scores**.

## Files

- `main.c` — computes the regression line and R²
- `data.csv` — dataset used by the example

## Build

```bash
gcc -O2 -Wall -Wextra -std=c11 -o linear_regression main.c -lm
./linear_regression
```

## Example output

The program prints:

- regression equation
- coefficient of determination (R²)
- a few sample predictions
