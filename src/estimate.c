#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>

double** am(int r, int c) {
    double** mat = malloc(r * sizeof(double*));
    for (int i = 0; i < r; i++) {
        mat[i] = malloc(c * sizeof(double));
    }
    return mat;
}

void free_matrix(double** mat, int r) {
    for (int i = 0; i < r; i++) {
        free(mat[i]);
    }
    free(mat);
}

void train(const char* name, double*** X, double** Y, int* n, int* k) {
    FILE* f = fopen(name, "r");
    if (!f) {
        printf("error\n");
        exit(1);
    }
    char ty[6];
    fscanf(f, "%5s", ty);
    fscanf(f, "%d", k);
    fscanf(f, "%d", n);
    *X = am(*n, *k + 1);
    *Y = malloc(*n * sizeof(double));
    for (int i= 0; i < *n; i++) {
        (*X)[i][0] = 1.0;
        for (int j = 1; j <= *k; j++) {
            fscanf(f, "%lf", &((*X)[i][j]));
        }
        fscanf(f, "%lf", &((*Y)[i]));
    }
    fclose(f);
}

void read(const char* name, double*** X, int* m, int k) {
    FILE* f = fopen(name, "r");
    if (!f) {
        printf("error\n");
        exit(1);
    }
    char ty[6];
    int fk;
    fscanf(f, "%5s", ty);
    fscanf(f, "%d", &fk);
    fscanf(f, "%d", m);
    if (fk != k) {
        printf("error\n");
        exit(1);
    }
    *X = am(*m, k + 1);
    for (int i = 0; i < *m; i++) {
        (*X)[i][0] = 1.0;
        fscanf(f, "%lf", &((*X)[i][1]));
        for (int j = 2; j <= k; j++) {
            fscanf(f, "%lf", &((*X)[i][j]));
        }
    }
    fclose(f);
}


double** t(double** A, int r, int c) {
    double** T = am(c, r);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            T[j][i] = A[i][j];
        }
    }
    return T;
}

double** mult(double** A, int r1, int c1, double** B, int r2, int c2) {
    double** C = am(r1, c2);
    for (int i = 0; i < r1; i++) {
        for (int k = 0; k < c1; k++) {
            double te = A[i][k];
            for (int j = 0; j < c2; j++) {
                if (k == 0) {
                    C[i][j] = 0;
                }
                C[i][j]+= te * B[k][j];
            }
        }
    }
    return C;
}
void im(double** A, int z) {
    double** I = am(z, z);
    for (int i = 0; i < z; i++) {
        for (int j = 0; j < z; j++) {
            I[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    for (int i = 0; i < z; i++) {
        double diag = A[i][i];
        for (int j = 0; j < z; j++) {
            A[i][j] /= diag;
            I[i][j] /= diag;
        }
        for (int k = 0; k < z; k++) {
            if (k != i) {
                double fat = A[k][i];
                for (int j = 0; j < z; j++) {
                    A[k][j] -= fat * A[i][j];
                    I[k][j] -= fat * I[i][j];
                }
            }
        }
    }
    for (int i = 0; i < z; i++) {
        for (int j = 0; j < z; j++) {
            A[i][j] = I[i][j];
        }
    }
    free_matrix(I, z);
}
int main(int argc, char* argv[]) {
    if (argc !=3) {
        printf("error\n");
        return 1;
    }
    double **X, *Y, **X_test;
    int n, k, m;
    train(argv[1], &X, &Y, &n, &k);
    read(argv[2], &X_test, &m, k);
    double** Xt = t(X, n, k+ 1);
    double** XtX = mult(Xt, k +1, n, X, n, k + 1);
    im(XtX, k + 1);
    double** XtY = am(k + 1, 1);
    for (int i = 0; i <= k; i++) {
        XtY[i][0]= 0;
        for (int j = 0; j < n; j++) {
            XtY[i][0] += Xt[i][j] * Y[j];
        }
    }
    double** W = mult(XtX, k + 1, k + 1, XtY, k + 1, 1);
    for (int i = 0; i< m; i++) {
        double s = 0;
        for (int j = 0; j <= k; j++) {
            s += X_test[i][j] * W[j][0];
        }
        int rp = (int)(s + 0.5);
        printf("%d\n", rp);
    }
    free_matrix(X, n);
    free_matrix(Xt, k + 1);
    free_matrix(XtX, k + 1);
    free_matrix(XtY, k+ 1);
    free_matrix(W, k + 1);
    free_matrix(X_test, m);
    free(Y);
    return 0;
}
