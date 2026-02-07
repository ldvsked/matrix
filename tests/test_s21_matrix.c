#include <check.h>
#include <math.h>
#include <stdlib.h>

#include "../src/s21_matrix.h"

// =============== s21_create_matrix ===============
START_TEST(test_s21_create_matrix_normal) {
  matrix_t m;
  int result = s21_create_matrix(3, 4, &m);
  ck_assert_int_eq(0, result);
  ck_assert_int_eq(3, m.rows);
  ck_assert_int_eq(4, m.columns);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_s21_create_matrix_1x1) {
  matrix_t m;
  int result = s21_create_matrix(1, 1, &m);
  ck_assert_int_eq(0, result);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_s21_create_matrix_large) {
  matrix_t m;
  int result = s21_create_matrix(100, 100, &m);
  ck_assert_int_eq(0, result);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_s21_create_matrix_zero_rows) {
  matrix_t m;
  int result = s21_create_matrix(0, 4, &m);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_s21_create_matrix_zero_cols) {
  matrix_t m;
  int result = s21_create_matrix(3, 0, &m);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_s21_create_matrix_negative_rows) {
  matrix_t m;
  int result = s21_create_matrix(-3, 4, &m);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_s21_create_matrix_negative_cols) {
  matrix_t m;
  int result = s21_create_matrix(3, -4, &m);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_s21_create_matrix_null_result) {
  int result = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_s21_create_matrix_square) {
  matrix_t m;
  int result = s21_create_matrix(5, 5, &m);
  ck_assert_int_eq(0, result);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_s21_create_matrix_rectangular) {
  matrix_t m;
  int result = s21_create_matrix(2, 5, &m);
  ck_assert_int_eq(0, result);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_s21_create_matrix_zero_both) {
  matrix_t m;
  int result = s21_create_matrix(0, 0, &m);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_s21_remove_matrix_null) {
  s21_remove_matrix(NULL);
  ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(test_s21_remove_matrix_double_free) {
  matrix_t m;
  int res = s21_create_matrix(2, 2, &m);
  ck_assert_int_eq(0, res);

  m.matrix[0][0] = 1.0;
  m.matrix[0][1] = 2.0;
  m.matrix[1][0] = 3.0;
  m.matrix[1][1] = 4.0;

  s21_remove_matrix(&m);
  s21_remove_matrix(&m);

  ck_assert_int_eq(m.rows, 0);
  ck_assert_int_eq(m.columns, 0);
}
END_TEST

START_TEST(test_s21_remove_matrix_matrix0_null) {
  matrix_t m;
  int res = s21_create_matrix(2, 2, &m);
  ck_assert_int_eq(0, res);

  free(m.matrix[0]);
  m.matrix[0] = NULL;

  s21_remove_matrix(&m);
  ck_assert_int_eq(m.rows, 0);
  ck_assert_int_eq(m.columns, 0);
}
END_TEST

START_TEST(test_s21_remove_matrix_after_calc_complements) {
  matrix_t A, result;
  int res = s21_create_matrix(3, 3, &A);
  ck_assert_int_eq(0, res);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 4.0;
  A.matrix[1][2] = 2.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = 2.0;
  A.matrix[2][2] = 1.0;

  res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);

  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(result.rows, 0);
}
END_TEST

START_TEST(test_s21_remove_matrix_after_inverse) {
  matrix_t A, result;
  int res = s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(0, res);

  A.matrix[0][0] = 4.0;
  A.matrix[0][1] = 7.0;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 6.0;

  res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);

  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(result.rows, 0);
}
END_TEST

START_TEST(test_s21_remove_matrix_after_mult) {
  matrix_t A, B, result;
  int res = s21_create_matrix(2, 2, &A);
  ck_assert_int_eq(0, res);

  res = s21_create_matrix(2, 2, &B);
  ck_assert_int_eq(0, res);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 5.0;
  B.matrix[0][1] = 6.0;
  B.matrix[1][0] = 7.0;
  B.matrix[1][1] = 8.0;

  res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);

  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(B.rows, 0);
  ck_assert_int_eq(result.rows, 0);
}
END_TEST

START_TEST(test_s21_remove_matrix_large_matrix) {
  matrix_t m;
  int res = s21_create_matrix(100, 100, &m);
  ck_assert_int_eq(0, res);

  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      m.matrix[i][j] = i + j;
    }
  }

  s21_remove_matrix(&m);
  ck_assert_int_eq(m.rows, 0);
  ck_assert_int_eq(m.columns, 0);
}
END_TEST
// =============== s21_eq_matrix ===============
START_TEST(test_s21_eq_matrix_normal) {
  matrix_t A, B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;
  A.matrix[1][2] = 5.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;
  B.matrix[1][2] = 5.0;

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = матрицы равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_different) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.1;

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(0, result);  // 0 = матрицы НЕ равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_small_difference) {
  matrix_t A, B;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 1.0000001;
  B.matrix[0][0] = 1.0000002;

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = равны (разница < 1e-6)
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_different_sizes) {
  matrix_t A, B;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(0, result);  // 0 = не равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_null) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int result = s21_eq_matrix(&A, NULL);
  ck_assert_int_eq(0, result);  // 0 = не равны
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_eq_matrix_negative) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = -1.5;
  A.matrix[0][1] = -2.5;
  A.matrix[1][0] = -3.5;
  A.matrix[1][1] = -4.5;

  B.matrix[0][0] = -1.5;
  B.matrix[0][1] = -2.5;
  B.matrix[1][0] = -3.5;
  B.matrix[1][1] = -4.5;

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_fractional) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.333333;
  A.matrix[0][1] = 0.666667;
  A.matrix[1][0] = 0.123456;
  A.matrix[1][1] = 0.654321;

  B.matrix[0][0] = 0.333333;
  B.matrix[0][1] = 0.666667;
  B.matrix[1][0] = 0.123456;
  B.matrix[1][1] = 0.654321;

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_zero) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = 0.0;
      B.matrix[i][j] = 0.0;
    }
  }

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_1x1) {
  matrix_t A, B;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 42.0;
  B.matrix[0][0] = 42.0;

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_eq_matrix_identity) {
  matrix_t A, B;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
      B.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int result = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(1, result);  // 1 = равны
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// =============== s21_sum_matrix ===============
START_TEST(test_s21_sum_matrix_normal) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 5.0;
  B.matrix[0][1] = 6.0;
  B.matrix[1][0] = 7.0;
  B.matrix[1][1] = 8.0;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(6.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(8.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(10.0, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(12.0, result.matrix[1][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_different_sizes) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(3, 3, &B);

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sum_matrix_negative) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_fractional) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.111111;
  A.matrix[0][1] = 0.222222;
  A.matrix[1][0] = 0.333333;
  A.matrix[1][1] = 0.444444;

  B.matrix[0][0] = 0.555555;
  B.matrix[0][1] = 0.666666;
  B.matrix[1][0] = 0.777777;
  B.matrix[1][1] = 0.888888;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.666666, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.888888, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_null) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  int res = s21_sum_matrix(NULL, &B, &result);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  res = s21_sum_matrix(&A, NULL, &result);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  res = s21_sum_matrix(&A, &B, NULL);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sum_matrix_3x3) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i + j;
      B.matrix[i][j] = i + j;
    }
  }

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(2 * (i + j), result.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_rectangular) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  B.matrix[0][0] = 6.0;
  B.matrix[0][1] = 5.0;
  B.matrix[0][2] = 4.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 2.0;
  B.matrix[1][2] = 1.0;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(7.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(7.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_zero_result) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 5.0;
  A.matrix[0][1] = -5.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = 3.0;

  B.matrix[0][0] = -5.0;
  B.matrix[0][1] = 5.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = -3.0;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[1][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_large) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1000000.0;
  A.matrix[0][1] = 2000000.0;
  B.matrix[0][0] = 3000000.0;
  B.matrix[0][1] = 4000000.0;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(4000000.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(6000000.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sum_matrix_1x1) {
  matrix_t A, B, result;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 42.5;
  B.matrix[0][0] = 57.5;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(100.0, result.matrix[0][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// Добавь в существующие тесты - проверка разных комбинаций размеров
START_TEST(test_s21_sum_matrix_different_rows_only) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 3, &B);  // Разные rows, одинаковые columns

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(2, res);  // Ошибка - разные размеры

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sum_matrix_different_cols_only) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 4, &B);  // Одинаковые rows, разные columns

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(2, res);  // Ошибка - разные размеры

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

// =============== s21_sub_matrix ===============
START_TEST(test_s21_sub_matrix_different_both) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(4, 5, &B);  // Разные и rows и columns

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(2, res);  // Ошибка - разные размеры

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sub_matrix_normal) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 10.0;
  A.matrix[0][1] = 10.0;
  A.matrix[1][0] = 10.0;
  A.matrix[1][1] = 10.0;

  B.matrix[0][0] = 1.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 3.0;
  B.matrix[1][1] = 4.0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(9.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(8.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_negative_result) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 10.0;
  B.matrix[0][1] = 10.0;
  B.matrix[1][0] = 10.0;
  B.matrix[1][1] = 10.0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(-9.0, result.matrix[0][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_different_sizes) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sub_matrix_fractional) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.111111;
  A.matrix[0][1] = 2.222222;
  B.matrix[0][0] = 0.111111;
  B.matrix[0][1] = 0.222222;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_null) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  int res = s21_sub_matrix(NULL, &B, NULL);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_sub_matrix_zero) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 5.0;
  A.matrix[0][1] = 5.0;
  B.matrix[0][0] = 5.0;
  B.matrix[0][1] = 5.0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_3x3) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = 10.0;
      B.matrix[i][j] = i + j;
    }
  }

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(10.0 - (i + j), result.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_rectangular) {
  matrix_t A, B, result;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(3, 2, &B);

  A.matrix[0][0] = 7.0;
  A.matrix[0][1] = 8.0;
  B.matrix[0][0] = 3.0;
  B.matrix[0][1] = 4.0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(4.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(4.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_same_matrix) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 5.0;
  A.matrix[0][1] = 6.0;

  int res = s21_sub_matrix(&A, &A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_sub_matrix_1x1) {
  matrix_t A, B, result;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 100.0;
  B.matrix[0][0] = 75.5;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(24.5, result.matrix[0][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// =============== s21_mult_number ===============
START_TEST(test_s21_mult_number_normal) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_mult_number(&A, 2.5, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(2.5, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(5.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(7.5, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(10.0, result.matrix[1][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_zero) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;

  int res = s21_mult_number(&A, 0.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_negative) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;

  int res = s21_mult_number(&A, -1.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(-1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(-2.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_fractional) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 4.0;

  int res = s21_mult_number(&A, 0.5, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_null) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_mult_number(NULL, 2.0, NULL);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_mult_number_large_matrix) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i + j + 1;
    }
  }

  int res = s21_mult_number(&A, 3.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  ck_assert_double_eq_tol(3.0, result.matrix[0][0], 1e-6);  // 1*3
  ck_assert_double_eq_tol(6.0, result.matrix[0][1], 1e-6);  // 2*3
  ck_assert_double_eq_tol(6.0, result.matrix[1][0], 1e-6);  // 2*3

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_one) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 5.0;
  A.matrix[0][1] = 6.0;

  int res = s21_mult_number(&A, 1.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(5.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(6.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_rectangular) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  int res = s21_mult_number(&A, 2.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(2.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(4.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(6.0, result.matrix[0][2], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_decimal) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0.1;
  A.matrix[0][1] = 0.2;

  int res = s21_mult_number(&A, 10.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_number_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 7.0;

  int res = s21_mult_number(&A, 3.0, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(21.0, result.matrix[0][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// =============== s21_mult_matrix ===============
START_TEST(test_s21_mult_matrix_normal) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  B.matrix[0][0] = 7.0;
  B.matrix[0][1] = 8.0;
  B.matrix[1][0] = 9.0;
  B.matrix[1][1] = 10.0;
  B.matrix[2][0] = 11.0;
  B.matrix[2][1] = 12.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);                                  // 0 = OK
  ck_assert_double_eq_tol(58.0, result.matrix[0][0], 1e-6);  // 1*7 + 2*9 + 3*11
  ck_assert_double_eq_tol(64.0, result.matrix[0][1],
                          1e-6);  // 1*8 + 2*10 + 3*12
  ck_assert_double_eq_tol(139.0, result.matrix[1][0],
                          1e-6);  // 4*7 + 5*9 + 6*11
  ck_assert_double_eq_tol(154.0, result.matrix[1][1],
                          1e-6);  // 4*8 + 5*10 + 6*12

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_incompatible) {
  matrix_t A, B, result;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_mult_matrix_square) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  B.matrix[0][0] = 5.0;
  B.matrix[0][1] = 6.0;
  B.matrix[1][0] = 7.0;
  B.matrix[1][1] = 8.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);                                  // 0 = OK
  ck_assert_double_eq_tol(19.0, result.matrix[0][0], 1e-6);  // 1*5 + 2*7
  ck_assert_double_eq_tol(22.0, result.matrix[0][1], 1e-6);  // 1*6 + 2*8
  ck_assert_double_eq_tol(43.0, result.matrix[1][0], 1e-6);  // 3*5 + 4*7
  ck_assert_double_eq_tol(50.0, result.matrix[1][1], 1e-6);  // 3*6 + 4*8

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_null) {
  matrix_t A, B;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  int res = s21_mult_matrix(NULL, &B, NULL);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_s21_mult_matrix_with_identity) {
  matrix_t A, B, result;
  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  // Заполняем A
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = i * 3 + j + 1;
    }
  }

  // Создаем единичную матрицу B
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      B.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // A * I = A
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(A.matrix[i][j], result.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_fractional) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 0.5;
  A.matrix[1][0] = 0.5;
  A.matrix[1][1] = 0.5;

  B.matrix[0][0] = 2.0;
  B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 2.0;
  B.matrix[1][1] = 2.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);                                 // 0 = OK
  ck_assert_double_eq_tol(2.0, result.matrix[0][0], 1e-6);  // 0.5*2 + 0.5*2
  ck_assert_double_eq_tol(2.0, result.matrix[0][1], 1e-6);  // 0.5*2 + 0.5*2

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_1x3_3x1) {
  matrix_t A, B, result;
  s21_create_matrix(1, 3, &A);
  s21_create_matrix(3, 1, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  B.matrix[0][0] = 4.0;
  B.matrix[1][0] = 5.0;
  B.matrix[2][0] = 6.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);                                  // 0 = OK
  ck_assert_double_eq_tol(32.0, result.matrix[0][0], 1e-6);  // 1*4 + 2*5 + 3*6

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_3x1_1x3) {
  matrix_t A, B, result;
  s21_create_matrix(3, 1, &A);
  s21_create_matrix(1, 3, &B);

  A.matrix[0][0] = 1.0;
  A.matrix[1][0] = 2.0;
  A.matrix[2][0] = 3.0;
  B.matrix[0][0] = 4.0;
  B.matrix[0][1] = 5.0;
  B.matrix[0][2] = 6.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);                                 // 0 = OK
  ck_assert_double_eq_tol(4.0, result.matrix[0][0], 1e-6);  // 1*4
  ck_assert_double_eq_tol(5.0, result.matrix[0][1], 1e-6);  // 1*5
  ck_assert_double_eq_tol(6.0, result.matrix[0][2], 1e-6);  // 1*6
  ck_assert_double_eq_tol(8.0, result.matrix[1][0], 1e-6);  // 2*4

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_zero) {
  matrix_t A, B, result;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  // Заполняем нулями
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      A.matrix[i][j] = 0.0;
      B.matrix[i][j] = 5.0;
    }
  }

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_mult_matrix_1x1) {
  matrix_t A, B, result;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);

  A.matrix[0][0] = 7.0;
  B.matrix[0][0] = 3.0;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(21.0, result.matrix[0][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

// =============== s21_transpose ===============
START_TEST(test_s21_transpose_normal) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_int_eq(3, result.rows);
  ck_assert_int_eq(2, result.columns);
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(4.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(5.0, result.matrix[1][1], 1e-6);
  ck_assert_double_eq_tol(3.0, result.matrix[2][0], 1e-6);
  ck_assert_double_eq_tol(6.0, result.matrix[2][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_square) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = 9.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(4.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(7.0, result.matrix[0][2], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[1][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_1x3) {
  matrix_t A, result;
  s21_create_matrix(1, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_int_eq(3, result.rows);
  ck_assert_int_eq(1, result.columns);
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(3.0, result.matrix[2][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_3x1) {
  matrix_t A, result;
  s21_create_matrix(3, 1, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[1][0] = 2.0;
  A.matrix[2][0] = 3.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_int_eq(1, result.rows);
  ck_assert_int_eq(3, result.columns);
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(2.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(3.0, result.matrix[0][2], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_null) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  int res = s21_transpose(NULL, NULL);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_transpose_identity) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Транспонированная единичная матрица = сама себе
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(A.matrix[i][j], result.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 42.0;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_int_eq(1, result.rows);
  ck_assert_int_eq(1, result.columns);
  ck_assert_double_eq_tol(42.0, result.matrix[0][0], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_double_transpose) {
  matrix_t A, result1, result2;
  s21_create_matrix(2, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;

  int res1 = s21_transpose(&A, &result1);
  ck_assert_int_eq(0, res1);  // 0 = OK

  int res2 = s21_transpose(&result1, &result2);
  ck_assert_int_eq(0, res2);  // 0 = OK

  // (A^T)^T = A
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(A.matrix[i][j], result2.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result1);
  s21_remove_matrix(&result2);
}
END_TEST

START_TEST(test_s21_transpose_fractional) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.5;
  A.matrix[0][1] = 2.5;
  A.matrix[1][0] = 3.5;
  A.matrix[1][1] = 4.5;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.5, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(3.5, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(2.5, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(4.5, result.matrix[1][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_transpose_zero_matrix) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  // Нулевая матрица
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = 0.0;
    }
  }

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Проверяем что все элементы 0
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 2; j++) {
      ck_assert_double_eq_tol(0.0, result.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// =============== s21_determinant ===============
START_TEST(test_s21_determinant_1x1) {
  matrix_t A;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 5.0;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(5.0, det, 1e-6);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_2x2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);                  // 0 = OK
  ck_assert_double_eq_tol(-2.0, det, 1e-6);  // 1*4 - 2*3 = -2

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_3x3) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = 9.0;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);                 // 0 = OK
  ck_assert_double_eq_tol(0.0, det, 1e-6);  // Должен быть 0

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_not_square) {
  matrix_t A;
  s21_create_matrix(2, 3, &A);

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_null) {
  double det;
  int res = s21_determinant(NULL, &det);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица
}
END_TEST

START_TEST(test_s21_determinant_negative) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(-2.0, det,
                          1e-6);  // (-1)*(-4) - (-2)*(-3) = 4 - 6 = -2

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_identity) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  // Единичная матрица 3x3
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.0, det, 1e-6);  // Детерминант единичной матрицы = 1

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_fractional) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 1.5;
  A.matrix[1][0] = 2.5;
  A.matrix[1][1] = 3.5;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(-2.0, det,
                          1e-6);  // 0.5*3.5 - 1.5*2.5 = 1.75 - 3.75 = -2.0

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_4x4) {
  matrix_t A;
  s21_create_matrix(4, 4, &A);

  // Простая матрица 4x4
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 0.0;
  A.matrix[0][2] = 0.0;
  A.matrix[0][3] = 0.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 2.0;
  A.matrix[1][2] = 0.0;
  A.matrix[1][3] = 0.0;
  A.matrix[2][0] = 0.0;
  A.matrix[2][1] = 0.0;
  A.matrix[2][2] = 3.0;
  A.matrix[2][3] = 0.0;
  A.matrix[3][0] = 0.0;
  A.matrix[3][1] = 0.0;
  A.matrix[3][2] = 0.0;
  A.matrix[3][3] = 4.0;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);                  // 0 = OK
  ck_assert_double_eq_tol(24.0, det, 1e-6);  // 1*2*3*4 = 24

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_determinant_zero_det) {
  matrix_t A;
  s21_create_matrix(3, 3, &A);

  // Матрица с двумя одинаковыми строками
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = 2.0;
  A.matrix[1][2] = 3.0;
  A.matrix[2][0] = 4.0;
  A.matrix[2][1] = 5.0;
  A.matrix[2][2] = 6.0;

  double det;
  int res = s21_determinant(&A, &det);
  ck_assert_int_eq(0, res);                 // 0 = OK
  ck_assert_double_eq_tol(0.0, det, 1e-6);  // Должен быть 0

  s21_remove_matrix(&A);
}
END_TEST

// =============== s21_calc_complements ===============
START_TEST(test_s21_calc_complements_3x3) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Матрица из примера в задании
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 4.0;
  A.matrix[1][2] = 2.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = 2.0;
  A.matrix[2][2] = 1.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Проверяем значения из примера
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(10.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(-20.0, result.matrix[0][2], 1e-6);
  ck_assert_double_eq_tol(4.0, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(-14.0, result.matrix[1][1], 1e-6);
  ck_assert_double_eq_tol(8.0, result.matrix[1][2], 1e-6);
  ck_assert_double_eq_tol(-8.0, result.matrix[2][0], 1e-6);
  ck_assert_double_eq_tol(-2.0, result.matrix[2][1], 1e-6);
  ck_assert_double_eq_tol(4.0, result.matrix[2][2], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_not_square) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_calc_complements_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 5.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK
  ck_assert_double_eq_tol(1.0, result.matrix[0][0],
                          1e-6);  // Для 1x1 алг. дополнение = 1

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_2x2) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 4.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Для матрицы 2x2: Cij = (-1)^(i+j) * Mij
  // M00 = 4, C00 = 4
  // M01 = 3, C01 = -3
  // M10 = 2, C10 = -2
  // M11 = 1, C11 = 1
  ck_assert_double_eq_tol(4.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(-3.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(-2.0, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(1.0, result.matrix[1][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_null) {
  matrix_t result;
  int res = s21_calc_complements(NULL, &result);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица
}
END_TEST

START_TEST(test_s21_calc_complements_identity) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Для единичной матрицы алг. дополнения:
  // На диагонали: 1, вне диагонали: 0
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (i == j) {
        ck_assert_double_eq_tol(1.0, result.matrix[i][j], 1e-6);
      } else {
        ck_assert_double_eq_tol(0.0, result.matrix[i][j], 1e-6);
      }
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_fractional) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 1.5;
  A.matrix[1][0] = 2.5;
  A.matrix[1][1] = 3.5;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  ck_assert_double_eq_tol(3.5, result.matrix[0][0], 1e-6);  // M00 = 3.5
  ck_assert_double_eq_tol(-2.5, result.matrix[0][1],
                          1e-6);  // M01 = 2.5, C01 = -2.5
  ck_assert_double_eq_tol(-1.5, result.matrix[1][0],
                          1e-6);  // M10 = 1.5, C10 = -1.5
  ck_assert_double_eq_tol(0.5, result.matrix[1][1], 1e-6);  // M11 = 0.5

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_negative) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  ck_assert_double_eq_tol(-4.0, result.matrix[0][0], 1e-6);  // M00 = -4
  ck_assert_double_eq_tol(3.0, result.matrix[0][1], 1e-6);  // M01 = -3, C01 = 3
  ck_assert_double_eq_tol(2.0, result.matrix[1][0], 1e-6);  // M10 = -2, C10 = 2
  ck_assert_double_eq_tol(-1.0, result.matrix[1][1], 1e-6);  // M11 = -1

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_zero_row) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Матрица с нулевой строкой
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 0.0;
  A.matrix[1][2] = 0.0;
  A.matrix[2][0] = 4.0;
  A.matrix[2][1] = 5.0;
  A.matrix[2][2] = 6.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Проверяем несколько значений
  ck_assert_double_eq_tol(0.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(0.0, result.matrix[0][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_calc_complements_symmetric) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Симметричная матрица
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 1.0;
  A.matrix[0][2] = 1.0;
  A.matrix[1][0] = 1.0;
  A.matrix[1][1] = 2.0;
  A.matrix[1][2] = 1.0;
  A.matrix[2][0] = 1.0;
  A.matrix[2][1] = 1.0;
  A.matrix[2][2] = 2.0;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Для симметричной матрицы алг. дополнения тоже симметричны
  ck_assert_double_eq_tol(result.matrix[0][1], result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(result.matrix[0][2], result.matrix[2][0], 1e-6);
  ck_assert_double_eq_tol(result.matrix[1][2], result.matrix[2][1], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

// =============== s21_inverse_matrix ===============
START_TEST(test_s21_inverse_matrix_3x3) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Матрица из примера в задании
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 5.0;
  A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 6.0;
  A.matrix[1][1] = 3.0;
  A.matrix[1][2] = 4.0;
  A.matrix[2][0] = 5.0;
  A.matrix[2][1] = -2.0;
  A.matrix[2][2] = -3.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Проверяем значения из примера
  ck_assert_double_eq_tol(1.0, result.matrix[0][0], 1e-6);
  ck_assert_double_eq_tol(-1.0, result.matrix[0][1], 1e-6);
  ck_assert_double_eq_tol(1.0, result.matrix[0][2], 1e-6);
  ck_assert_double_eq_tol(-38.0, result.matrix[1][0], 1e-6);
  ck_assert_double_eq_tol(41.0, result.matrix[1][1], 1e-6);
  ck_assert_double_eq_tol(-34.0, result.matrix[1][2], 1e-6);
  ck_assert_double_eq_tol(27.0, result.matrix[2][0], 1e-6);
  ck_assert_double_eq_tol(-29.0, result.matrix[2][1], 1e-6);
  ck_assert_double_eq_tol(24.0, result.matrix[2][2], 1e-6);

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_singular) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Вырожденная матрица (определитель = 0)
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0;
  A.matrix[1][1] = 5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = 9.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления (обратной не существует)

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_not_square) {
  matrix_t A, result;
  s21_create_matrix(2, 3, &A);

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(2, res);  // 2 = ошибка вычисления

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_s21_inverse_matrix_null) {
  matrix_t result;
  int res = s21_inverse_matrix(NULL, &result);
  ck_assert_int_eq(1, res);  // 1 = некорректная матрица
}
END_TEST

START_TEST(test_s21_inverse_matrix_1x1) {
  matrix_t A, result;
  s21_create_matrix(1, 1, &A);

  A.matrix[0][0] = 5.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);                                 // 0 = OK
  ck_assert_double_eq_tol(0.2, result.matrix[0][0], 1e-6);  // 1/5 = 0.2

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_2x2) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 4.0;
  A.matrix[0][1] = 7.0;
  A.matrix[1][0] = 2.0;
  A.matrix[1][1] = 6.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Обратная матрица 2x2: (1/det) * [d -b; -c a]
  // det = 4*6 - 7*2 = 24 - 14 = 10
  ck_assert_double_eq_tol(0.6, result.matrix[0][0], 1e-6);   // 6/10 = 0.6
  ck_assert_double_eq_tol(-0.7, result.matrix[0][1], 1e-6);  // -7/10 = -0.7
  ck_assert_double_eq_tol(-0.2, result.matrix[1][0], 1e-6);  // -2/10 = -0.2
  ck_assert_double_eq_tol(0.4, result.matrix[1][1], 1e-6);   // 4/10 = 0.4

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_identity) {
  matrix_t A, result;
  s21_create_matrix(3, 3, &A);

  // Единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Обратная единичной матрице = сама себе
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(A.matrix[i][j], result.matrix[i][j], 1e-6);
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_fractional) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = 0.5;
  A.matrix[0][1] = 1.5;
  A.matrix[1][0] = 2.5;
  A.matrix[1][1] = 3.5;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // det = 0.5*3.5 - 1.5*2.5 = 1.75 - 3.75 = -2.0
  ck_assert_double_eq_tol(-1.75, result.matrix[0][0], 1e-6);  // 3.5/-2 = -1.75
  ck_assert_double_eq_tol(0.75, result.matrix[0][1], 1e-6);   // -1.5/-2 = 0.75
  ck_assert_double_eq_tol(1.25, result.matrix[1][0], 1e-6);   // -2.5/-2 = 1.25
  ck_assert_double_eq_tol(-0.25, result.matrix[1][1], 1e-6);  // 0.5/-2 = -0.25

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_negative) {
  matrix_t A, result;
  s21_create_matrix(2, 2, &A);

  A.matrix[0][0] = -1.0;
  A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -3.0;
  A.matrix[1][1] = -4.0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(0, res);  // 0 = OK

  // det = (-1)*(-4) - (-2)*(-3) = 4 - 6 = -2
  ck_assert_double_eq_tol(2.0, result.matrix[0][0], 1e-6);   // -4/-2 = 2
  ck_assert_double_eq_tol(-1.0, result.matrix[0][1], 1e-6);  // 2/-2 = -1
  ck_assert_double_eq_tol(-1.5, result.matrix[1][0], 1e-6);  // -3/-2 = 1.5
  ck_assert_double_eq_tol(0.5, result.matrix[1][1], 1e-6);   // -1/-2 = -0.5

  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_s21_inverse_matrix_check_product) {
  matrix_t A, inv, product;
  s21_create_matrix(3, 3, &A);

  // Создаем случайную матрицу с ненулевым определителем
  A.matrix[0][0] = 2.0;
  A.matrix[0][1] = 1.0;
  A.matrix[0][2] = 1.0;
  A.matrix[1][0] = 3.0;
  A.matrix[1][1] = 2.0;
  A.matrix[1][2] = 1.0;
  A.matrix[2][0] = 1.0;
  A.matrix[2][1] = 1.0;
  A.matrix[2][2] = 1.0;

  int res = s21_inverse_matrix(&A, &inv);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Проверяем: A * A^(-1) = I
  res = s21_mult_matrix(&A, &inv, &product);
  ck_assert_int_eq(0, res);  // 0 = OK

  // Должна получиться единичная матрица
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (i == j) {
        ck_assert_double_eq_tol(1.0, product.matrix[i][j], 1e-6);
      } else {
        ck_assert_double_eq_tol(0.0, product.matrix[i][j], 1e-6);
      }
    }
  }

  s21_remove_matrix(&A);
  s21_remove_matrix(&inv);
  s21_remove_matrix(&product);
}
END_TEST

Suite *test_s21_matrix_suite(void) {
  Suite *s = suite_create("test_s21_matrix");

  // Создание матриц
  TCase *tc_create_matrix = tcase_create("create_matrix");
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_normal);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_1x1);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_large);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_zero_rows);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_zero_cols);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_negative_rows);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_negative_cols);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_null_result);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_square);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_rectangular);
  tcase_add_test(tc_create_matrix, test_s21_create_matrix_zero_both);

  // Сравнение матриц
  TCase *tc_eq_matrix = tcase_create("eq_matrix");
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_normal);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_different);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_small_difference);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_different_sizes);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_null);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_negative);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_fractional);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_zero);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_1x1);
  tcase_add_test(tc_eq_matrix, test_s21_eq_matrix_identity);

  // Сложение матриц
  TCase *tc_sum_matrix = tcase_create("sum_matrix");
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_normal);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_different_sizes);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_negative);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_fractional);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_null);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_3x3);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_rectangular);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_zero_result);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_large);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_1x1);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_different_rows_only);
  tcase_add_test(tc_sum_matrix, test_s21_sum_matrix_different_cols_only);

  // Вычитание матриц
  TCase *tc_sub_matrix = tcase_create("sub_matrix");
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_normal);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_negative_result);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_different_sizes);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_fractional);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_null);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_zero);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_3x3);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_rectangular);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_same_matrix);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_1x1);
  tcase_add_test(tc_sub_matrix, test_s21_sub_matrix_different_both);

  // Умножение на число
  TCase *tc_mult_number = tcase_create("mult_number");
  tcase_add_test(tc_mult_number, test_s21_mult_number_normal);
  tcase_add_test(tc_mult_number, test_s21_mult_number_zero);
  tcase_add_test(tc_mult_number, test_s21_mult_number_negative);
  tcase_add_test(tc_mult_number, test_s21_mult_number_fractional);
  tcase_add_test(tc_mult_number, test_s21_mult_number_null);
  tcase_add_test(tc_mult_number, test_s21_mult_number_large_matrix);
  tcase_add_test(tc_mult_number, test_s21_mult_number_one);
  tcase_add_test(tc_mult_number, test_s21_mult_number_rectangular);
  tcase_add_test(tc_mult_number, test_s21_mult_number_decimal);
  tcase_add_test(tc_mult_number, test_s21_mult_number_1x1);

  // Умножение матриц
  TCase *tc_mult_matrix = tcase_create("mult_matrix");
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_normal);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_incompatible);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_square);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_null);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_with_identity);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_fractional);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_1x3_3x1);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_3x1_1x3);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_zero);
  tcase_add_test(tc_mult_matrix, test_s21_mult_matrix_1x1);

  // Транспонирование
  TCase *tc_transpose = tcase_create("transpose");
  tcase_add_test(tc_transpose, test_s21_transpose_normal);
  tcase_add_test(tc_transpose, test_s21_transpose_square);
  tcase_add_test(tc_transpose, test_s21_transpose_1x3);
  tcase_add_test(tc_transpose, test_s21_transpose_3x1);
  tcase_add_test(tc_transpose, test_s21_transpose_null);
  tcase_add_test(tc_transpose, test_s21_transpose_identity);
  tcase_add_test(tc_transpose, test_s21_transpose_1x1);
  tcase_add_test(tc_transpose, test_s21_transpose_double_transpose);
  tcase_add_test(tc_transpose, test_s21_transpose_fractional);
  tcase_add_test(tc_transpose, test_s21_transpose_zero_matrix);

  // Определитель
  TCase *tc_determinant = tcase_create("determinant");
  tcase_add_test(tc_determinant, test_s21_determinant_1x1);
  tcase_add_test(tc_determinant, test_s21_determinant_2x2);
  tcase_add_test(tc_determinant, test_s21_determinant_3x3);
  tcase_add_test(tc_determinant, test_s21_determinant_not_square);
  tcase_add_test(tc_determinant, test_s21_determinant_null);
  tcase_add_test(tc_determinant, test_s21_determinant_negative);
  tcase_add_test(tc_determinant, test_s21_determinant_identity);
  tcase_add_test(tc_determinant, test_s21_determinant_fractional);
  tcase_add_test(tc_determinant, test_s21_determinant_4x4);
  tcase_add_test(tc_determinant, test_s21_determinant_zero_det);

  // Алгебраические дополнения
  TCase *tc_calc_complements = tcase_create("calc_complements");
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_3x3);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_not_square);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_1x1);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_2x2);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_null);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_identity);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_fractional);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_negative);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_zero_row);
  tcase_add_test(tc_calc_complements, test_s21_calc_complements_symmetric);

  // Обратная матрица
  TCase *tc_inverse_matrix = tcase_create("inverse_matrix");
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_3x3);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_singular);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_not_square);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_null);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_1x1);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_2x2);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_identity);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_fractional);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_negative);
  tcase_add_test(tc_inverse_matrix, test_s21_inverse_matrix_check_product);

  TCase *tc_remove_matrix = tcase_create("remove_matrix");
  tcase_add_test(tc_remove_matrix, test_s21_remove_matrix_null);
  tcase_add_test(tc_remove_matrix, test_s21_remove_matrix_double_free);
  tcase_add_test(tc_remove_matrix, test_s21_remove_matrix_matrix0_null);
  tcase_add_test(tc_remove_matrix,
                 test_s21_remove_matrix_after_calc_complements);
  tcase_add_test(tc_remove_matrix, test_s21_remove_matrix_after_inverse);
  tcase_add_test(tc_remove_matrix, test_s21_remove_matrix_after_mult);
  tcase_add_test(tc_remove_matrix, test_s21_remove_matrix_large_matrix);

  suite_add_tcase(s, tc_remove_matrix);

  // Добавляем все кейсы в сьют
  suite_add_tcase(s, tc_create_matrix);
  suite_add_tcase(s, tc_eq_matrix);
  suite_add_tcase(s, tc_sum_matrix);
  suite_add_tcase(s, tc_sub_matrix);
  suite_add_tcase(s, tc_mult_number);
  suite_add_tcase(s, tc_mult_matrix);
  suite_add_tcase(s, tc_transpose);
  suite_add_tcase(s, tc_determinant);
  suite_add_tcase(s, tc_calc_complements);
  suite_add_tcase(s, tc_inverse_matrix);

  return s;
}

int main() {
  Suite *s = test_s21_matrix_suite();

  SRunner *runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);

  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return failed ? 1 : 0;
}