/*
 * File: dkf_filiter.c
 *
 * Code generated for Simulink model 'drone_algorithm'.
 *
 * Model version                  : 1.78
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Sat Dec 19 17:40:12 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "dkf_filiter.h"
#include "rtwtypes.h"
#include <string.h>
#include "drone_algorithm_private.h"
#include <math.h>
#include "rt_nonfinite.h"

/* Forward declaration for local functions */
static void drone_algorithm_inv(const real32_T x[16], real32_T y[16]);
static void drone_algorithm_mpower(const real32_T a[16], real_T b, real32_T c[16]);
static void drone_algorithm_mrdiv(const real32_T A[8], const real32_T B[4],
  real32_T Y[8]);

/* Function for MATLAB Function: '<Root>/MATLAB Function' */
static void drone_algorithm_inv(const real32_T x[16], real32_T y[16])
{
  int32_T d_k;
  int32_T ijA;
  int32_T jA;
  int32_T jj;
  int32_T kAcol;
  int32_T n;
  int32_T pipk;
  real32_T A[16];
  real32_T smax;
  int8_T ipiv[4];
  int8_T p[4];
  for (pipk = 0; pipk < 16; pipk++) {
    A[pipk] = x[pipk];
    y[pipk] = 0.0F;
  }

  ipiv[0] = 1;
  ipiv[1] = 2;
  ipiv[2] = 3;
  for (pipk = 0; pipk < 3; pipk++) {
    jj = pipk * 5;
    n = 5 - pipk;
    jA = 0;
    smax = fabsf(A[jj]);
    for (d_k = 2; d_k < n; d_k++) {
      real32_T s;
      s = fabsf(A[(jj + d_k) - 1]);
      if (s > smax) {
        jA = d_k - 1;
        smax = s;
      }
    }

    if (A[jj + jA] != 0.0F) {
      if (jA != 0) {
        n = pipk + jA;
        ipiv[pipk] = (int8_T)(n + 1);
        smax = A[pipk];
        A[pipk] = A[n];
        A[n] = smax;
        smax = A[pipk + 4];
        A[pipk + 4] = A[n + 4];
        A[n + 4] = smax;
        smax = A[pipk + 8];
        A[pipk + 8] = A[n + 8];
        A[n + 8] = smax;
        smax = A[pipk + 12];
        A[pipk + 12] = A[n + 12];
        A[n + 12] = smax;
      }

      n = (jj - pipk) + 4;
      for (jA = jj + 2; jA <= n; jA++) {
        A[jA - 1] /= A[jj];
      }
    }

    n = 2 - pipk;
    jA = jj + 6;
    for (d_k = 0; d_k <= n; d_k++) {
      smax = A[((d_k << 2) + jj) + 4];
      if (smax != 0.0F) {
        kAcol = (jA - pipk) + 2;
        for (ijA = jA; ijA <= kAcol; ijA++) {
          A[ijA - 1] += A[((jj + ijA) - jA) + 1] * -smax;
        }
      }

      jA += 4;
    }
  }

  p[0] = 1;
  p[1] = 2;
  p[2] = 3;
  p[3] = 4;
  if (ipiv[0] > 1) {
    pipk = p[ipiv[0] - 1];
    p[ipiv[0] - 1] = 1;
    p[0] = (int8_T)pipk;
  }

  if (ipiv[1] > 2) {
    pipk = p[ipiv[1] - 1];
    p[ipiv[1] - 1] = p[1];
    p[1] = (int8_T)pipk;
  }

  if (ipiv[2] > 3) {
    pipk = p[ipiv[2] - 1];
    p[ipiv[2] - 1] = p[2];
    p[2] = (int8_T)pipk;
  }

  for (n = 0; n < 4; n++) {
    jj = (p[n] - 1) << 2;
    y[n + jj] = 1.0F;
    for (jA = n + 1; jA < 5; jA++) {
      pipk = (jj + jA) - 1;
      if (y[pipk] != 0.0F) {
        for (d_k = jA + 1; d_k < 5; d_k++) {
          kAcol = (jj + d_k) - 1;
          y[kAcol] -= A[(((jA - 1) << 2) + d_k) - 1] * y[pipk];
        }
      }
    }
  }

  for (n = 0; n < 4; n++) {
    jA = n << 2;
    for (d_k = 3; d_k >= 0; d_k--) {
      kAcol = d_k << 2;
      pipk = d_k + jA;
      smax = y[pipk];
      if (smax != 0.0F) {
        y[pipk] = smax / A[d_k + kAcol];
        for (ijA = 0; ijA < d_k; ijA++) {
          jj = ijA + jA;
          y[jj] -= A[ijA + kAcol] * y[pipk];
        }
      }
    }
  }
}

/* Function for MATLAB Function: '<Root>/MATLAB Function' */
static void drone_algorithm_mpower(const real32_T a[16], real_T b, real32_T c[16])
{
  real_T e;
  real_T ed2;
  int32_T b_n;
  int32_T c_tmp;
  int32_T exitg1;
  int32_T k;
  int32_T n;
  int32_T nb;
  int32_T nbitson;
  real32_T aBuffer[16];
  real32_T b_a[16];
  real32_T cBuffer[16];
  real32_T cBuffer_0[16];
  real32_T c_0;
  real32_T c_1;
  real32_T c_2;
  real32_T c_3;
  real32_T tmp;
  boolean_T aBufferInUse;
  boolean_T firstmult;
  boolean_T lsb;
  if (floor(b) == b) {
    e = fabs(b);
    if (e <= 2.147483647E+9) {
      memcpy(&b_a[0], &a[0], sizeof(real32_T) << 4U);
      n = (int32_T)e;
      b_n = n;
      nbitson = 0;
      nb = -2;
      while (b_n > 0) {
        nb++;
        if (((uint32_T)b_n & 1U) != 0U) {
          nbitson++;
        }

        b_n >>= 1;
      }

      if (e <= 2.0) {
        if (b == 2.0) {
          for (b_n = 0; b_n < 4; b_n++) {
            c_0 = 0.0F;
            c_1 = 0.0F;
            c_2 = 0.0F;
            c_3 = 0.0F;
            for (nbitson = 0; nbitson < 4; nbitson++) {
              tmp = a[(b_n << 2) + nbitson];
              c_tmp = nbitson << 2;
              c_0 += a[c_tmp] * tmp;
              c_1 += a[c_tmp + 1] * tmp;
              c_2 += a[c_tmp + 2] * tmp;
              c_3 += a[c_tmp + 3] * tmp;
            }

            c_tmp = b_n << 2;
            c[c_tmp + 3] = c_3;
            c[c_tmp + 2] = c_2;
            c[c_tmp + 1] = c_1;
            c[c_tmp] = c_0;
          }
        } else if (b == 1.0) {
          memcpy(&c[0], &a[0], sizeof(real32_T) << 4U);
        } else if (b == -1.0) {
          drone_algorithm_inv(a, c);
        } else if (b == -2.0) {
          for (b_n = 0; b_n < 4; b_n++) {
            c_0 = 0.0F;
            c_1 = 0.0F;
            c_2 = 0.0F;
            c_3 = 0.0F;
            for (nbitson = 0; nbitson < 4; nbitson++) {
              tmp = a[(b_n << 2) + nbitson];
              n = nbitson << 2;
              c_0 += a[n] * tmp;
              c_1 += a[n + 1] * tmp;
              c_2 += a[n + 2] * tmp;
              c_3 += a[n + 3] * tmp;
            }

            n = b_n << 2;
            b_a[n + 3] = c_3;
            b_a[n + 2] = c_2;
            b_a[n + 1] = c_1;
            b_a[n] = c_0;
          }

          drone_algorithm_inv(b_a, c);
        } else {
          firstmult = false;
          for (b_n = 0; b_n < 16; b_n++) {
            if (!firstmult) {
              firstmult = rtIsNaNF(a[b_n]);
            }
          }

          if (firstmult) {
            for (b_n = 0; b_n < 16; b_n++) {
              c[b_n] = (rtNaNF);
            }
          } else {
            memset(&c[0], 0, sizeof(real32_T) << 4U);
            c[0] = 1.0F;
            c[5] = 1.0F;
            c[10] = 1.0F;
            c[15] = 1.0F;
          }
        }
      } else {
        firstmult = true;
        aBufferInUse = false;
        lsb = (((uint32_T)nbitson & 1U) != 0U);
        lsb = ((lsb && (b < 0.0)) || ((!lsb) && (b >= 0.0)));
        for (k = 0; k <= nb; k++) {
          if (((uint32_T)n & 1U) != 0U) {
            if (firstmult) {
              firstmult = false;
              if (lsb) {
                if (aBufferInUse) {
                  memcpy(&cBuffer[0], &aBuffer[0], sizeof(real32_T) << 4U);
                } else {
                  memcpy(&cBuffer[0], &b_a[0], sizeof(real32_T) << 4U);
                }
              } else if (aBufferInUse) {
                memcpy(&c[0], &aBuffer[0], sizeof(real32_T) << 4U);
              } else {
                memcpy(&c[0], &b_a[0], sizeof(real32_T) << 4U);
              }
            } else {
              if (aBufferInUse) {
                if (lsb) {
                  for (b_n = 0; b_n < 4; b_n++) {
                    c_0 = 0.0F;
                    c_1 = 0.0F;
                    c_2 = 0.0F;
                    c_3 = 0.0F;
                    for (nbitson = 0; nbitson < 4; nbitson++) {
                      tmp = aBuffer[(b_n << 2) + nbitson];
                      c_tmp = nbitson << 2;
                      c_0 += cBuffer[c_tmp] * tmp;
                      c_1 += cBuffer[c_tmp + 1] * tmp;
                      c_2 += cBuffer[c_tmp + 2] * tmp;
                      c_3 += cBuffer[c_tmp + 3] * tmp;
                    }

                    c_tmp = b_n << 2;
                    c[c_tmp + 3] = c_3;
                    c[c_tmp + 2] = c_2;
                    c[c_tmp + 1] = c_1;
                    c[c_tmp] = c_0;
                  }
                } else {
                  for (b_n = 0; b_n < 4; b_n++) {
                    c_0 = 0.0F;
                    c_1 = 0.0F;
                    c_2 = 0.0F;
                    c_3 = 0.0F;
                    for (nbitson = 0; nbitson < 4; nbitson++) {
                      tmp = aBuffer[(b_n << 2) + nbitson];
                      c_tmp = nbitson << 2;
                      c_0 += c[c_tmp] * tmp;
                      c_1 += c[c_tmp + 1] * tmp;
                      c_2 += c[c_tmp + 2] * tmp;
                      c_3 += c[c_tmp + 3] * tmp;
                    }

                    c_tmp = b_n << 2;
                    cBuffer[c_tmp + 3] = c_3;
                    cBuffer[c_tmp + 2] = c_2;
                    cBuffer[c_tmp + 1] = c_1;
                    cBuffer[c_tmp] = c_0;
                  }
                }
              } else if (lsb) {
                for (b_n = 0; b_n < 4; b_n++) {
                  c_0 = 0.0F;
                  c_1 = 0.0F;
                  c_2 = 0.0F;
                  c_3 = 0.0F;
                  for (nbitson = 0; nbitson < 4; nbitson++) {
                    tmp = b_a[(b_n << 2) + nbitson];
                    c_tmp = nbitson << 2;
                    c_0 += cBuffer[c_tmp] * tmp;
                    c_1 += cBuffer[c_tmp + 1] * tmp;
                    c_2 += cBuffer[c_tmp + 2] * tmp;
                    c_3 += cBuffer[c_tmp + 3] * tmp;
                  }

                  c_tmp = b_n << 2;
                  c[c_tmp + 3] = c_3;
                  c[c_tmp + 2] = c_2;
                  c[c_tmp + 1] = c_1;
                  c[c_tmp] = c_0;
                }
              } else {
                for (b_n = 0; b_n < 4; b_n++) {
                  c_0 = 0.0F;
                  c_1 = 0.0F;
                  c_2 = 0.0F;
                  c_3 = 0.0F;
                  for (nbitson = 0; nbitson < 4; nbitson++) {
                    tmp = b_a[(b_n << 2) + nbitson];
                    c_tmp = nbitson << 2;
                    c_0 += c[c_tmp] * tmp;
                    c_1 += c[c_tmp + 1] * tmp;
                    c_2 += c[c_tmp + 2] * tmp;
                    c_3 += c[c_tmp + 3] * tmp;
                  }

                  c_tmp = b_n << 2;
                  cBuffer[c_tmp + 3] = c_3;
                  cBuffer[c_tmp + 2] = c_2;
                  cBuffer[c_tmp + 1] = c_1;
                  cBuffer[c_tmp] = c_0;
                }
              }

              lsb = !lsb;
            }
          }

          n >>= 1;
          if (aBufferInUse) {
            for (b_n = 0; b_n < 4; b_n++) {
              c_0 = 0.0F;
              c_1 = 0.0F;
              c_2 = 0.0F;
              c_3 = 0.0F;
              for (nbitson = 0; nbitson < 4; nbitson++) {
                tmp = aBuffer[(b_n << 2) + nbitson];
                c_tmp = nbitson << 2;
                c_0 += aBuffer[c_tmp] * tmp;
                c_1 += aBuffer[c_tmp + 1] * tmp;
                c_2 += aBuffer[c_tmp + 2] * tmp;
                c_3 += aBuffer[c_tmp + 3] * tmp;
              }

              c_tmp = b_n << 2;
              b_a[c_tmp + 3] = c_3;
              b_a[c_tmp + 2] = c_2;
              b_a[c_tmp + 1] = c_1;
              b_a[c_tmp] = c_0;
            }
          } else {
            for (b_n = 0; b_n < 4; b_n++) {
              c_0 = 0.0F;
              c_1 = 0.0F;
              c_2 = 0.0F;
              c_3 = 0.0F;
              for (nbitson = 0; nbitson < 4; nbitson++) {
                tmp = b_a[(b_n << 2) + nbitson];
                c_tmp = nbitson << 2;
                c_0 += b_a[c_tmp] * tmp;
                c_1 += b_a[c_tmp + 1] * tmp;
                c_2 += b_a[c_tmp + 2] * tmp;
                c_3 += b_a[c_tmp + 3] * tmp;
              }

              c_tmp = b_n << 2;
              aBuffer[c_tmp + 3] = c_3;
              aBuffer[c_tmp + 2] = c_2;
              aBuffer[c_tmp + 1] = c_1;
              aBuffer[c_tmp] = c_0;
            }
          }

          aBufferInUse = !aBufferInUse;
        }

        if (firstmult) {
          if (b < 0.0) {
            if (aBufferInUse) {
              drone_algorithm_inv(aBuffer, c);
            } else {
              drone_algorithm_inv(b_a, c);
            }
          } else if (aBufferInUse) {
            memcpy(&c[0], &aBuffer[0], sizeof(real32_T) << 4U);
          } else {
            memcpy(&c[0], &b_a[0], sizeof(real32_T) << 4U);
          }
        } else if (b < 0.0) {
          for (b_n = 0; b_n < 4; b_n++) {
            c_0 = 0.0F;
            c_1 = 0.0F;
            c_2 = 0.0F;
            c_3 = 0.0F;
            for (nbitson = 0; nbitson < 4; nbitson++) {
              n = (b_n << 2) + nbitson;
              tmp = aBuffer[n];
              c_tmp = nbitson << 2;
              c_0 += c[c_tmp] * tmp;
              c_1 += c[c_tmp + 1] * tmp;
              c_2 += c[c_tmp + 2] * tmp;
              c_3 += c[c_tmp + 3] * tmp;
              cBuffer_0[n] = 0.0F;
            }

            c_tmp = b_n << 2;
            cBuffer[c_tmp + 3] = c_3;
            cBuffer[c_tmp + 2] = c_2;
            cBuffer[c_tmp + 1] = c_1;
            cBuffer[c_tmp] = c_0;
            c_0 = cBuffer_0[c_tmp];
            c_1 = cBuffer_0[c_tmp + 1];
            c_2 = cBuffer_0[c_tmp + 2];
            c_3 = cBuffer_0[c_tmp + 3];
            for (nbitson = 0; nbitson < 4; nbitson++) {
              tmp = b_a[c_tmp + nbitson];
              n = nbitson << 2;
              c_0 += c[n] * tmp;
              c_1 += c[n + 1] * tmp;
              c_2 += c[n + 2] * tmp;
              c_3 += c[n + 3] * tmp;
            }

            cBuffer_0[c_tmp + 3] = c_3;
            cBuffer_0[c_tmp + 2] = c_2;
            cBuffer_0[c_tmp + 1] = c_1;
            cBuffer_0[c_tmp] = c_0;
          }

          if (aBufferInUse) {
            memcpy(&b_a[0], &cBuffer[0], sizeof(real32_T) << 4U);
          } else {
            memcpy(&b_a[0], &cBuffer_0[0], sizeof(real32_T) << 4U);
          }

          drone_algorithm_inv(b_a, c);
        } else {
          for (b_n = 0; b_n < 4; b_n++) {
            c_0 = 0.0F;
            c_1 = 0.0F;
            c_2 = 0.0F;
            c_3 = 0.0F;
            for (nbitson = 0; nbitson < 4; nbitson++) {
              n = (b_n << 2) + nbitson;
              tmp = aBuffer[n];
              c_tmp = nbitson << 2;
              c_0 += cBuffer[c_tmp] * tmp;
              c_1 += cBuffer[c_tmp + 1] * tmp;
              c_2 += cBuffer[c_tmp + 2] * tmp;
              c_3 += cBuffer[c_tmp + 3] * tmp;
              c[n] = 0.0F;
            }

            c_tmp = b_n << 2;
            cBuffer_0[c_tmp + 3] = c_3;
            cBuffer_0[c_tmp + 2] = c_2;
            cBuffer_0[c_tmp + 1] = c_1;
            cBuffer_0[c_tmp] = c_0;
            c_0 = c[c_tmp];
            c_1 = c[c_tmp + 1];
            c_2 = c[c_tmp + 2];
            c_3 = c[c_tmp + 3];
            for (nbitson = 0; nbitson < 4; nbitson++) {
              tmp = b_a[c_tmp + nbitson];
              n = nbitson << 2;
              c_0 += cBuffer[n] * tmp;
              c_1 += cBuffer[n + 1] * tmp;
              c_2 += cBuffer[n + 2] * tmp;
              c_3 += cBuffer[n + 3] * tmp;
            }

            c[c_tmp + 3] = c_3;
            c[c_tmp + 2] = c_2;
            c[c_tmp + 1] = c_1;
            c[c_tmp] = c_0;
          }

          if (aBufferInUse) {
            memcpy(&c[0], &cBuffer_0[0], sizeof(real32_T) << 4U);
          }
        }
      }
    } else {
      memcpy(&b_a[0], &a[0], sizeof(real32_T) << 4U);
      if (!rtIsInf(b)) {
        firstmult = true;
        do {
          exitg1 = 0;
          ed2 = floor(e / 2.0);
          if (2.0 * ed2 != e) {
            if (firstmult) {
              memcpy(&c[0], &b_a[0], sizeof(real32_T) << 4U);
              firstmult = false;
            } else {
              for (b_n = 0; b_n < 4; b_n++) {
                c_0 = 0.0F;
                c_1 = 0.0F;
                c_2 = 0.0F;
                c_3 = 0.0F;
                for (nbitson = 0; nbitson < 4; nbitson++) {
                  tmp = b_a[(b_n << 2) + nbitson];
                  c_tmp = nbitson << 2;
                  c_0 += c[c_tmp] * tmp;
                  c_1 += c[c_tmp + 1] * tmp;
                  c_2 += c[c_tmp + 2] * tmp;
                  c_3 += c[c_tmp + 3] * tmp;
                }

                c_tmp = b_n << 2;
                cBuffer[c_tmp + 3] = c_3;
                cBuffer[c_tmp + 2] = c_2;
                cBuffer[c_tmp + 1] = c_1;
                cBuffer[c_tmp] = c_0;
              }

              memcpy(&c[0], &cBuffer[0], sizeof(real32_T) << 4U);
            }
          }

          if (ed2 == 0.0) {
            exitg1 = 1;
          } else {
            e = ed2;
            for (b_n = 0; b_n < 4; b_n++) {
              c_0 = 0.0F;
              c_1 = 0.0F;
              c_2 = 0.0F;
              c_3 = 0.0F;
              for (nbitson = 0; nbitson < 4; nbitson++) {
                tmp = b_a[(b_n << 2) + nbitson];
                c_tmp = nbitson << 2;
                c_0 += b_a[c_tmp] * tmp;
                c_1 += b_a[c_tmp + 1] * tmp;
                c_2 += b_a[c_tmp + 2] * tmp;
                c_3 += b_a[c_tmp + 3] * tmp;
              }

              c_tmp = b_n << 2;
              aBuffer[c_tmp + 3] = c_3;
              aBuffer[c_tmp + 2] = c_2;
              aBuffer[c_tmp + 1] = c_1;
              aBuffer[c_tmp] = c_0;
            }

            memcpy(&b_a[0], &aBuffer[0], sizeof(real32_T) << 4U);
          }
        } while (exitg1 == 0);

        if (b < 0.0) {
          memcpy(&b_a[0], &c[0], sizeof(real32_T) << 4U);
          drone_algorithm_inv(b_a, c);
        }
      } else {
        for (b_n = 0; b_n < 16; b_n++) {
          c[b_n] = (rtNaNF);
        }
      }
    }
  } else {
    for (b_n = 0; b_n < 16; b_n++) {
      c[b_n] = (rtNaNF);
    }
  }
}

real32_T rt_roundf_snf(real32_T u)
{
  real32_T y;
  if (fabsf(u) < 8.388608E+6F) {
    if (u >= 0.5F) {
      y = floorf(u + 0.5F);
    } else if (u > -0.5F) {
      y = u * 0.0F;
    } else {
      y = ceilf(u - 0.5F);
    }
  } else {
    y = u;
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/MATLAB Function' */
static void drone_algorithm_mrdiv(const real32_T A[8], const real32_T B[4],
  real32_T Y[8])
{
  int32_T Y_tmp;
  int32_T r1;
  int32_T r2;
  real32_T a21;
  real32_T a22;
  real32_T a22_tmp;
  if (fabsf(B[1]) > fabsf(B[0])) {
    r1 = 1;
    r2 = 0;
  } else {
    r1 = 0;
    r2 = 1;
  }

  a21 = B[r2] / B[r1];
  a22_tmp = B[r1 + 2];
  a22 = B[r2 + 2] - a22_tmp * a21;
  Y_tmp = r1 << 2;
  Y[Y_tmp] = A[0] / B[r1];
  r2 <<= 2;
  Y[r2] = (A[4] - Y[Y_tmp] * a22_tmp) / a22;
  Y[Y_tmp] -= Y[r2] * a21;
  Y[Y_tmp + 1] = A[1] / B[r1];
  Y[r2 + 1] = (A[5] - Y[Y_tmp + 1] * a22_tmp) / a22;
  Y[Y_tmp + 1] -= Y[r2 + 1] * a21;
  Y[Y_tmp + 2] = A[2] / B[r1];
  Y[r2 + 2] = (A[6] - Y[Y_tmp + 2] * a22_tmp) / a22;
  Y[Y_tmp + 2] -= Y[r2 + 2] * a21;
  Y[Y_tmp + 3] = A[3] / B[r1];
  Y[r2 + 3] = (A[7] - Y[Y_tmp + 3] * a22_tmp) / a22;
  Y[Y_tmp + 3] -= Y[r2 + 3] * a21;
}

/* System initialize for atomic system: '<Root>/MATLAB Function' */
void dkf_filiter_Init(DW_dkf_filiter_T *localDW)
{
  int32_T i;
  static const int8_T tmp[8] = { 1, 0, 0, 1, 0, 0, 0, 0 };

  for (i = 0; i < 8; i++) {
    localDW->H[i] = tmp[i];
  }

  localDW->Ts = 0.01F;
  memset(&localDW->P[0], 0, sizeof(real32_T) << 4U);
  memset(&localDW->Q[0], 0, sizeof(real32_T) << 4U);
  localDW->P[0] = 0.01F;
  localDW->P[10] = 1.0E-6F;
  localDW->P[1] = 0.0F;
  localDW->P[11] = 0.0F;
  localDW->P[4] = 0.0F;
  localDW->P[14] = 0.0F;
  localDW->P[5] = 0.01F;
  localDW->P[15] = 1.0E-6F;
  localDW->Q[0] = 0.001F;
  localDW->Q[10] = 1.0E-8F;
  localDW->Q[1] = 0.0F;
  localDW->Q[11] = 0.0F;
  localDW->Q[4] = 0.0F;
  localDW->Q[14] = 0.0F;
  localDW->Q[5] = 0.001F;
  localDW->Q[15] = 1.0E-8F;
  localDW->delay_flow = 2;
  localDW->delay_radar = 10;
  localDW->hist_len = 15;
  localDW->hist_idx = 1;
}

/* Output and update for atomic system: '<Root>/MATLAB Function' */
void dkf_filiter(const real32_T rtu_a_imu[2], const int16_T rtu_v_flow[2], const
                 int16_T rtu_v_radar[2], uint8_T rtu_flag_flow, uint8_T
                 rtu_flag_radar, int16_T *rty_vx_est, int16_T *rty_vy_est,
                 DW_dkf_filiter_T *localDW)
{
  int32_T P_hist_tmp;
  int32_T b_I_tmp;
  int32_T b_I_tmp_0;
  int32_T i;
  int32_T idx_flow;
  int32_T x_tmp;
  real32_T b_I_0[16];
  real32_T b_I_1[16];
  real32_T tmp_1[16];
  real32_T K_flow[8];
  real32_T tmp_2[8];
  real32_T tmp_3[8];
  real32_T tmp[4];
  real32_T tmp_0[4];
  real32_T rtu_v_flow_0[2];
  real32_T K_flow_0;
  real32_T Q;
  real32_T b_I_2;
  real32_T b_I_3;
  real32_T rtu_v_flow_1;
  int8_T b_I[16];
  if (!localDW->x_not_empty) {
    localDW->x_not_empty = true;
    memset(&localDW->F[0], 0, sizeof(real32_T) << 4U);
    localDW->F[0] = 1.0F;
    localDW->F[5] = 1.0F;
    localDW->F[10] = 1.0F;
    localDW->F[15] = 1.0F;
    localDW->F[8] = -localDW->Ts;
    localDW->F[13] = -localDW->Ts;
    localDW->R_flow[0] = 0.03F;
    localDW->R_radar[0] = 0.01F;
    localDW->R_flow[1] = 0.0F;
    localDW->R_radar[1] = 0.0F;
    localDW->R_flow[2] = 0.0F;
    localDW->R_radar[2] = 0.0F;
    localDW->R_flow[3] = 0.03F;
    localDW->R_radar[3] = 0.01F;
    drone_algorithm_mpower(localDW->F, (real_T)localDW->delay_flow, localDW->F2);
    drone_algorithm_mpower(localDW->F, (real_T)localDW->delay_radar,
      localDW->F10);
    for (i = 0; i < 16; i++) {
      Q = localDW->Q[i];
      localDW->Qd_flow[i] = Q * (real32_T)localDW->delay_flow;
      localDW->Qd_radar[i] = Q * (real32_T)localDW->delay_radar;
    }
  }

  Q = 0.0F;
  rtu_v_flow_1 = 0.0F;
  K_flow_0 = 0.0F;
  b_I_2 = 0.0F;
  for (i = 0; i < 4; i++) {
    b_I_3 = localDW->x[i];
    P_hist_tmp = i << 2;
    Q += localDW->F[P_hist_tmp] * b_I_3;
    rtu_v_flow_1 += localDW->F[P_hist_tmp + 1] * b_I_3;
    K_flow_0 += localDW->F[P_hist_tmp + 2] * b_I_3;
    b_I_2 += localDW->F[P_hist_tmp + 3] * b_I_3;
  }

  tmp[3] = b_I_2;
  tmp[2] = K_flow_0;
  tmp[1] = rtu_v_flow_1;
  tmp[0] = Q;
  tmp_0[0] = localDW->Ts * rtu_a_imu[0];
  Q = localDW->Ts * 0.0F;
  tmp_0[2] = Q;
  tmp_0[1] = localDW->Ts * rtu_a_imu[1];
  tmp_0[3] = Q;
  for (i = 0; i < 4; i++) {
    localDW->x[i] = tmp[i] + tmp_0[i];
    Q = 0.0F;
    rtu_v_flow_1 = 0.0F;
    K_flow_0 = 0.0F;
    b_I_2 = 0.0F;
    for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
      b_I_3 = localDW->P[(i << 2) + P_hist_tmp];
      x_tmp = P_hist_tmp << 2;
      Q += localDW->F[x_tmp] * b_I_3;
      rtu_v_flow_1 += localDW->F[x_tmp + 1] * b_I_3;
      K_flow_0 += localDW->F[x_tmp + 2] * b_I_3;
      b_I_2 += localDW->F[x_tmp + 3] * b_I_3;
    }

    P_hist_tmp = i << 2;
    tmp_1[P_hist_tmp + 3] = b_I_2;
    tmp_1[P_hist_tmp + 2] = K_flow_0;
    tmp_1[P_hist_tmp + 1] = rtu_v_flow_1;
    tmp_1[P_hist_tmp] = Q;
  }

  for (i = 0; i < 4; i++) {
    Q = tmp_1[i + 4];
    rtu_v_flow_1 = tmp_1[i];
    K_flow_0 = tmp_1[i + 8];
    b_I_2 = tmp_1[i + 12];
    for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
      idx_flow = (P_hist_tmp << 2) + i;
      localDW->P[idx_flow] = (((localDW->F[P_hist_tmp + 4] * Q + rtu_v_flow_1 *
        localDW->F[P_hist_tmp]) + localDW->F[P_hist_tmp + 8] * K_flow_0) +
        localDW->F[P_hist_tmp + 12] * b_I_2) + localDW->Q[idx_flow];
    }

    localDW->x_hist[i + ((localDW->hist_idx - 1) << 2)] = localDW->x[i];
  }

  for (i = 0; i < 4; i++) {
    P_hist_tmp = i << 2;
    idx_flow = ((localDW->hist_idx - 1) << 4) + P_hist_tmp;
    localDW->P_hist[idx_flow] = localDW->P[P_hist_tmp];
    localDW->P_hist[idx_flow + 1] = localDW->P[P_hist_tmp + 1];
    localDW->P_hist[idx_flow + 2] = localDW->P[P_hist_tmp + 2];
    localDW->P_hist[idx_flow + 3] = localDW->P[P_hist_tmp + 3];
  }

  if (rtu_flag_flow == 1) {
    if ((localDW->hist_idx >= 0) && (localDW->delay_flow < localDW->hist_idx -
         MAX_int32_T)) {
      P_hist_tmp = MAX_int32_T;
      i = MAX_int32_T;
    } else if ((localDW->hist_idx < 0) && (localDW->delay_flow >
                localDW->hist_idx - MIN_int32_T)) {
      P_hist_tmp = MIN_int32_T;
      i = MIN_int32_T;
    } else {
      P_hist_tmp = localDW->hist_idx - localDW->delay_flow;
      i = P_hist_tmp;
    }

    idx_flow = i - 1;
    if (P_hist_tmp < 1) {
      if ((P_hist_tmp < 0) && (localDW->hist_len < MIN_int32_T - P_hist_tmp)) {
        i = MIN_int32_T;
      } else if ((P_hist_tmp > 0) && (localDW->hist_len > MAX_int32_T
                  - P_hist_tmp)) {
        i = MAX_int32_T;
      } else {
        i = P_hist_tmp + localDW->hist_len;
      }

      idx_flow = i - 1;
    }

    for (i = 0; i < 2; i++) {
      P_hist_tmp = i << 2;
      K_flow[P_hist_tmp] = (real32_T)localDW->H[i];
      K_flow[P_hist_tmp + 1] = (real32_T)localDW->H[i + 2];
      K_flow[P_hist_tmp + 2] = (real32_T)localDW->H[i + 4];
      K_flow[P_hist_tmp + 3] = (real32_T)localDW->H[i + 6];
    }

    for (i = 0; i < 4; i++) {
      Q = 0.0F;
      rtu_v_flow_1 = 0.0F;
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        K_flow_0 = localDW->P_hist[((i << 2) + P_hist_tmp) + (idx_flow << 4)];
        x_tmp = P_hist_tmp << 1;
        Q += (real32_T)localDW->H[x_tmp] * K_flow_0;
        rtu_v_flow_1 += (real32_T)localDW->H[x_tmp + 1] * K_flow_0;
      }

      P_hist_tmp = i << 1;
      tmp_2[P_hist_tmp + 1] = rtu_v_flow_1;
      tmp_2[P_hist_tmp] = Q;
    }

    for (i = 0; i < 2; i++) {
      Q = 0.0F;
      rtu_v_flow_1 = 0.0F;
      K_flow_0 = 0.0F;
      b_I_2 = 0.0F;
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        b_I_3 = K_flow[(i << 2) + P_hist_tmp];
        x_tmp = (P_hist_tmp << 2) + (idx_flow << 4);
        Q += localDW->P_hist[x_tmp] * b_I_3;
        rtu_v_flow_1 += localDW->P_hist[x_tmp + 1] * b_I_3;
        K_flow_0 += localDW->P_hist[x_tmp + 2] * b_I_3;
        b_I_2 += localDW->P_hist[x_tmp + 3] * b_I_3;
      }

      P_hist_tmp = i << 2;
      tmp_3[P_hist_tmp + 3] = b_I_2;
      tmp_3[P_hist_tmp + 2] = K_flow_0;
      tmp_3[P_hist_tmp + 1] = rtu_v_flow_1;
      tmp_3[P_hist_tmp] = Q;
      Q = tmp_2[i + 2];
      rtu_v_flow_1 = tmp_2[i];
      K_flow_0 = tmp_2[i + 4];
      b_I_2 = tmp_2[i + 6];
      for (P_hist_tmp = 0; P_hist_tmp < 2; P_hist_tmp++) {
        x_tmp = P_hist_tmp << 2;
        b_I_tmp = (P_hist_tmp << 1) + i;
        tmp[b_I_tmp] = (((K_flow[x_tmp + 1] * Q + K_flow[x_tmp] * rtu_v_flow_1)
                         + K_flow[x_tmp + 2] * K_flow_0) + K_flow[x_tmp + 3] *
                        b_I_2) + localDW->R_flow[b_I_tmp];
      }
    }

    drone_algorithm_mrdiv(tmp_3, tmp, K_flow);
    for (i = 0; i < 16; i++) {
      b_I[i] = 0;
    }

    b_I[0] = 1;
    b_I[5] = 1;
    b_I[10] = 1;
    b_I[15] = 1;
    for (i = 0; i < 2; i++) {
      P_hist_tmp = idx_flow << 2;
      rtu_v_flow_0[i] = (real32_T)rtu_v_flow[i] - (((localDW->x_hist[P_hist_tmp
        + 1] * (real32_T)localDW->H[i + 2] + localDW->x_hist[P_hist_tmp] *
        (real32_T)localDW->H[i]) + localDW->x_hist[P_hist_tmp + 2] * (real32_T)
        localDW->H[i + 4]) + localDW->x_hist[P_hist_tmp + 3] * (real32_T)
        localDW->H[i + 6]);
    }

    Q = rtu_v_flow_0[1];
    rtu_v_flow_1 = rtu_v_flow_0[0];
    for (i = 0; i < 4; i++) {
      tmp[i] = (K_flow[i + 4] * Q + K_flow[i] * rtu_v_flow_1) + localDW->x_hist
        [(idx_flow << 2) + i];
      localDW->x[i] = 0.0F;
    }

    for (i = 0; i < 4; i++) {
      Q = tmp[i];
      rtu_v_flow_1 = K_flow[i + 4];
      K_flow_0 = K_flow[i];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        x_tmp = (i << 2) + P_hist_tmp;
        localDW->x[P_hist_tmp] += localDW->F2[x_tmp] * Q;
        b_I_tmp = P_hist_tmp << 1;
        b_I_tmp_0 = (P_hist_tmp << 2) + i;
        b_I_0[b_I_tmp_0] = (real32_T)b_I[b_I_tmp_0] - ((real32_T)localDW->
          H[b_I_tmp + 1] * rtu_v_flow_1 + (real32_T)localDW->H[b_I_tmp] *
          K_flow_0);
        b_I_1[x_tmp] = 0.0F;
      }
    }

    for (i = 0; i < 4; i++) {
      b_I_tmp = i << 2;
      rtu_v_flow_1 = b_I_1[b_I_tmp];
      K_flow_0 = b_I_1[b_I_tmp + 1];
      b_I_2 = b_I_1[b_I_tmp + 2];
      b_I_3 = b_I_1[b_I_tmp + 3];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        x_tmp = b_I_tmp + P_hist_tmp;
        Q = localDW->P_hist[(idx_flow << 4) + x_tmp];
        b_I_tmp_0 = P_hist_tmp << 2;
        rtu_v_flow_1 += b_I_0[b_I_tmp_0] * Q;
        K_flow_0 += b_I_0[b_I_tmp_0 + 1] * Q;
        b_I_2 += b_I_0[b_I_tmp_0 + 2] * Q;
        b_I_3 += b_I_0[b_I_tmp_0 + 3] * Q;
        tmp_1[x_tmp] = 0.0F;
      }

      b_I_1[b_I_tmp + 3] = b_I_3;
      b_I_1[b_I_tmp + 2] = b_I_2;
      b_I_1[b_I_tmp + 1] = K_flow_0;
      b_I_1[b_I_tmp] = rtu_v_flow_1;
      Q = tmp_1[b_I_tmp];
      rtu_v_flow_1 = tmp_1[b_I_tmp + 1];
      K_flow_0 = tmp_1[b_I_tmp + 2];
      b_I_2 = tmp_1[b_I_tmp + 3];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        b_I_3 = b_I_1[b_I_tmp + P_hist_tmp];
        x_tmp = P_hist_tmp << 2;
        Q += localDW->F2[x_tmp] * b_I_3;
        rtu_v_flow_1 += localDW->F2[x_tmp + 1] * b_I_3;
        K_flow_0 += localDW->F2[x_tmp + 2] * b_I_3;
        b_I_2 += localDW->F2[x_tmp + 3] * b_I_3;
      }

      tmp_1[b_I_tmp + 3] = b_I_2;
      tmp_1[b_I_tmp + 2] = K_flow_0;
      tmp_1[b_I_tmp + 1] = rtu_v_flow_1;
      tmp_1[b_I_tmp] = Q;
    }

    for (i = 0; i < 4; i++) {
      Q = tmp_1[i + 4];
      rtu_v_flow_1 = tmp_1[i];
      K_flow_0 = tmp_1[i + 8];
      b_I_2 = tmp_1[i + 12];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        idx_flow = (P_hist_tmp << 2) + i;
        localDW->P[idx_flow] = (((localDW->F2[P_hist_tmp + 4] * Q + rtu_v_flow_1
          * localDW->F2[P_hist_tmp]) + localDW->F2[P_hist_tmp + 8] * K_flow_0) +
          localDW->F2[P_hist_tmp + 12] * b_I_2) + localDW->Qd_flow[idx_flow];
      }

      localDW->x_hist[i + ((localDW->hist_idx - 1) << 2)] = localDW->x[i];
    }

    for (i = 0; i < 4; i++) {
      P_hist_tmp = i << 2;
      idx_flow = ((localDW->hist_idx - 1) << 4) + P_hist_tmp;
      localDW->P_hist[idx_flow] = localDW->P[P_hist_tmp];
      localDW->P_hist[idx_flow + 1] = localDW->P[P_hist_tmp + 1];
      localDW->P_hist[idx_flow + 2] = localDW->P[P_hist_tmp + 2];
      localDW->P_hist[idx_flow + 3] = localDW->P[P_hist_tmp + 3];
    }
  }

  if (rtu_flag_radar == 1) {
    if ((localDW->hist_idx >= 0) && (localDW->delay_radar < localDW->hist_idx -
         MAX_int32_T)) {
      P_hist_tmp = MAX_int32_T;
      i = MAX_int32_T;
    } else if ((localDW->hist_idx < 0) && (localDW->delay_radar >
                localDW->hist_idx - MIN_int32_T)) {
      P_hist_tmp = MIN_int32_T;
      i = MIN_int32_T;
    } else {
      P_hist_tmp = localDW->hist_idx - localDW->delay_radar;
      i = P_hist_tmp;
    }

    idx_flow = i - 1;
    if (P_hist_tmp < 1) {
      if ((P_hist_tmp < 0) && (localDW->hist_len < MIN_int32_T - P_hist_tmp)) {
        i = MIN_int32_T;
      } else if ((P_hist_tmp > 0) && (localDW->hist_len > MAX_int32_T
                  - P_hist_tmp)) {
        i = MAX_int32_T;
      } else {
        i = P_hist_tmp + localDW->hist_len;
      }

      idx_flow = i - 1;
    }

    for (i = 0; i < 2; i++) {
      P_hist_tmp = i << 2;
      K_flow[P_hist_tmp] = (real32_T)localDW->H[i];
      K_flow[P_hist_tmp + 1] = (real32_T)localDW->H[i + 2];
      K_flow[P_hist_tmp + 2] = (real32_T)localDW->H[i + 4];
      K_flow[P_hist_tmp + 3] = (real32_T)localDW->H[i + 6];
    }

    for (i = 0; i < 4; i++) {
      Q = 0.0F;
      rtu_v_flow_1 = 0.0F;
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        K_flow_0 = localDW->P_hist[((i << 2) + P_hist_tmp) + (idx_flow << 4)];
        x_tmp = P_hist_tmp << 1;
        Q += (real32_T)localDW->H[x_tmp] * K_flow_0;
        rtu_v_flow_1 += (real32_T)localDW->H[x_tmp + 1] * K_flow_0;
      }

      P_hist_tmp = i << 1;
      tmp_2[P_hist_tmp + 1] = rtu_v_flow_1;
      tmp_2[P_hist_tmp] = Q;
    }

    for (i = 0; i < 2; i++) {
      Q = 0.0F;
      rtu_v_flow_1 = 0.0F;
      K_flow_0 = 0.0F;
      b_I_2 = 0.0F;
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        b_I_3 = K_flow[(i << 2) + P_hist_tmp];
        x_tmp = (P_hist_tmp << 2) + (idx_flow << 4);
        Q += localDW->P_hist[x_tmp] * b_I_3;
        rtu_v_flow_1 += localDW->P_hist[x_tmp + 1] * b_I_3;
        K_flow_0 += localDW->P_hist[x_tmp + 2] * b_I_3;
        b_I_2 += localDW->P_hist[x_tmp + 3] * b_I_3;
      }

      P_hist_tmp = i << 2;
      tmp_3[P_hist_tmp + 3] = b_I_2;
      tmp_3[P_hist_tmp + 2] = K_flow_0;
      tmp_3[P_hist_tmp + 1] = rtu_v_flow_1;
      tmp_3[P_hist_tmp] = Q;
      Q = tmp_2[i + 2];
      rtu_v_flow_1 = tmp_2[i];
      K_flow_0 = tmp_2[i + 4];
      b_I_2 = tmp_2[i + 6];
      for (P_hist_tmp = 0; P_hist_tmp < 2; P_hist_tmp++) {
        x_tmp = P_hist_tmp << 2;
        b_I_tmp = (P_hist_tmp << 1) + i;
        tmp[b_I_tmp] = (((K_flow[x_tmp + 1] * Q + K_flow[x_tmp] * rtu_v_flow_1)
                         + K_flow[x_tmp + 2] * K_flow_0) + K_flow[x_tmp + 3] *
                        b_I_2) + localDW->R_radar[b_I_tmp];
      }
    }

    drone_algorithm_mrdiv(tmp_3, tmp, K_flow);
    for (i = 0; i < 16; i++) {
      b_I[i] = 0;
    }

    b_I[0] = 1;
    b_I[5] = 1;
    b_I[10] = 1;
    b_I[15] = 1;
    for (i = 0; i < 2; i++) {
      P_hist_tmp = idx_flow << 2;
      rtu_v_flow_0[i] = (real32_T)rtu_v_radar[i] - (((localDW->x_hist[P_hist_tmp
        + 1] * (real32_T)localDW->H[i + 2] + localDW->x_hist[P_hist_tmp] *
        (real32_T)localDW->H[i]) + localDW->x_hist[P_hist_tmp + 2] * (real32_T)
        localDW->H[i + 4]) + localDW->x_hist[P_hist_tmp + 3] * (real32_T)
        localDW->H[i + 6]);
    }

    Q = rtu_v_flow_0[1];
    rtu_v_flow_1 = rtu_v_flow_0[0];
    for (i = 0; i < 4; i++) {
      tmp[i] = (K_flow[i + 4] * Q + K_flow[i] * rtu_v_flow_1) + localDW->x_hist
        [(idx_flow << 2) + i];
      localDW->x[i] = 0.0F;
    }

    for (i = 0; i < 4; i++) {
      Q = tmp[i];
      rtu_v_flow_1 = K_flow[i + 4];
      K_flow_0 = K_flow[i];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        x_tmp = (i << 2) + P_hist_tmp;
        localDW->x[P_hist_tmp] += localDW->F10[x_tmp] * Q;
        b_I_tmp = P_hist_tmp << 1;
        b_I_tmp_0 = (P_hist_tmp << 2) + i;
        b_I_0[b_I_tmp_0] = (real32_T)b_I[b_I_tmp_0] - ((real32_T)localDW->
          H[b_I_tmp + 1] * rtu_v_flow_1 + (real32_T)localDW->H[b_I_tmp] *
          K_flow_0);
        b_I_1[x_tmp] = 0.0F;
      }
    }

    for (i = 0; i < 4; i++) {
      b_I_tmp = i << 2;
      rtu_v_flow_1 = b_I_1[b_I_tmp];
      K_flow_0 = b_I_1[b_I_tmp + 1];
      b_I_2 = b_I_1[b_I_tmp + 2];
      b_I_3 = b_I_1[b_I_tmp + 3];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        x_tmp = b_I_tmp + P_hist_tmp;
        Q = localDW->P_hist[(idx_flow << 4) + x_tmp];
        b_I_tmp_0 = P_hist_tmp << 2;
        rtu_v_flow_1 += b_I_0[b_I_tmp_0] * Q;
        K_flow_0 += b_I_0[b_I_tmp_0 + 1] * Q;
        b_I_2 += b_I_0[b_I_tmp_0 + 2] * Q;
        b_I_3 += b_I_0[b_I_tmp_0 + 3] * Q;
        tmp_1[x_tmp] = 0.0F;
      }

      b_I_1[b_I_tmp + 3] = b_I_3;
      b_I_1[b_I_tmp + 2] = b_I_2;
      b_I_1[b_I_tmp + 1] = K_flow_0;
      b_I_1[b_I_tmp] = rtu_v_flow_1;
      Q = tmp_1[b_I_tmp];
      rtu_v_flow_1 = tmp_1[b_I_tmp + 1];
      K_flow_0 = tmp_1[b_I_tmp + 2];
      b_I_2 = tmp_1[b_I_tmp + 3];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        b_I_3 = b_I_1[b_I_tmp + P_hist_tmp];
        x_tmp = P_hist_tmp << 2;
        Q += localDW->F10[x_tmp] * b_I_3;
        rtu_v_flow_1 += localDW->F10[x_tmp + 1] * b_I_3;
        K_flow_0 += localDW->F10[x_tmp + 2] * b_I_3;
        b_I_2 += localDW->F10[x_tmp + 3] * b_I_3;
      }

      tmp_1[b_I_tmp + 3] = b_I_2;
      tmp_1[b_I_tmp + 2] = K_flow_0;
      tmp_1[b_I_tmp + 1] = rtu_v_flow_1;
      tmp_1[b_I_tmp] = Q;
    }

    for (i = 0; i < 4; i++) {
      Q = tmp_1[i + 4];
      rtu_v_flow_1 = tmp_1[i];
      K_flow_0 = tmp_1[i + 8];
      b_I_2 = tmp_1[i + 12];
      for (P_hist_tmp = 0; P_hist_tmp < 4; P_hist_tmp++) {
        idx_flow = (P_hist_tmp << 2) + i;
        localDW->P[idx_flow] = (((localDW->F10[P_hist_tmp + 4] * Q +
          rtu_v_flow_1 * localDW->F10[P_hist_tmp]) + localDW->F10[P_hist_tmp + 8]
          * K_flow_0) + localDW->F10[P_hist_tmp + 12] * b_I_2) +
          localDW->Qd_radar[idx_flow];
      }

      localDW->x_hist[i + ((localDW->hist_idx - 1) << 2)] = localDW->x[i];
    }

    for (i = 0; i < 4; i++) {
      P_hist_tmp = i << 2;
      idx_flow = ((localDW->hist_idx - 1) << 4) + P_hist_tmp;
      localDW->P_hist[idx_flow] = localDW->P[P_hist_tmp];
      localDW->P_hist[idx_flow + 1] = localDW->P[P_hist_tmp + 1];
      localDW->P_hist[idx_flow + 2] = localDW->P[P_hist_tmp + 2];
      localDW->P_hist[idx_flow + 3] = localDW->P[P_hist_tmp + 3];
    }
  }

  if (localDW->hist_idx <= 2147483646) {
    localDW->hist_idx++;
  }

  if (localDW->hist_idx > localDW->hist_len) {
    localDW->hist_idx = 1;
  }

  Q = rt_roundf_snf(localDW->x[0]);
  if (Q < 32768.0F) {
    if (Q >= -32768.0F) {
      *rty_vx_est = (int16_T)Q;
    } else {
      *rty_vx_est = MIN_int16_T;
    }
  } else {
    *rty_vx_est = MAX_int16_T;
  }

  Q = rt_roundf_snf(localDW->x[1]);
  if (Q < 32768.0F) {
    if (Q >= -32768.0F) {
      *rty_vy_est = (int16_T)Q;
    } else {
      *rty_vy_est = MIN_int16_T;
    }
  } else {
    *rty_vy_est = MAX_int16_T;
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
