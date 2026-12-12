#include <math.h>
#include <gsl/gsl_bspline.h>
#include <gsl/gsl_multifit.h>
#include <gsl/gsl_statistics.h>
#include <gsl/gsl_errno.h>
#include "gslerr.h"

void bspline_linear_fit( double *xin, double *yin, int n, int ncoeffs, int k,
                         double *xout, double *yout, double *yout_deriv,
                         double *yout_err, double *yout_deriv_err, int nout) {

  size_t nbreak = ncoeffs + 2 - k;
  int nderiv = 1; // number of derivatives to compute
  size_t i, j;
  gsl_bspline_workspace *bw;
  gsl_vector *B;
  gsl_matrix *dB = NULL;
  gsl_matrix *dB_nz = NULL;
  gsl_vector *c;
  gsl_matrix *X, *cov;
  gsl_multifit_linear_workspace *mw;

  //  fprintf(stderr, "n %d, nout %d, nbreak %d, ncoeffs %d, k %d\n",n, nout, nbreak, ncoeffs, k);
  bw = gsl_bspline_alloc(k, nbreak);
  B = gsl_vector_alloc(ncoeffs);
  if (yout_deriv != NULL) {
    dB = gsl_matrix_alloc(ncoeffs, nderiv + 1);
    dB_nz = gsl_matrix_alloc(k, nderiv + 1);
  }

  gsl_vector_const_view yv = gsl_vector_const_view_array(yin, n);

  X = gsl_matrix_alloc(n, ncoeffs);
  c = gsl_vector_alloc(ncoeffs);
  cov = gsl_matrix_alloc(ncoeffs, ncoeffs);

  mw = gsl_multifit_linear_alloc(n, ncoeffs);
  gsl_bspline_init_uniform(xin[0], xin[n-1], bw);

  /* construct the fit matrix X */
  for (i = 0; i < n; ++i)
    {
      /* compute B_j(xi) for all j */
      gsl_bspline_eval(xin[i], B, bw);

      /* fill in row i of X */
      for (j = 0; j < ncoeffs; ++j)
        {
          double Bj = gsl_vector_get(B, j);
          gsl_matrix_set(X, i, j, Bj);
        }
    }
  double chisq;
  gsl_multifit_linear(X, &yv.vector, c, cov, &chisq, mw);

  {
    double yi, yerr;

    if ( yout_deriv != NULL ) {
      size_t istart;
      gsl_matrix_view dB_sub;

      for (i = 0; i < nout; i++) {
        gsl_matrix_set_zero(dB);
        gsl_bspline_basis_deriv(xout[i], nderiv, dB_nz, &istart, bw);
        dB_sub = gsl_matrix_submatrix(dB, istart, 0, k, nderiv + 1);
        gsl_matrix_memcpy(&dB_sub.matrix, dB_nz);

        if ( yout != NULL ) {
          gsl_vector_const_view v0 = gsl_matrix_const_column(dB, 0);
          gsl_multifit_linear_est(&v0.vector, c, cov, &yi, &yerr);
          yout[i] = yi;
          if (yout_err != NULL) yout_err[i] = yerr;
        }

        gsl_vector_const_view v1 = gsl_matrix_const_column(dB, 1);
        gsl_multifit_linear_est(&v1.vector, c, cov, &yi, &yerr);
        yout_deriv[i] = yi;
        if (yout_deriv_err != NULL) yout_deriv_err[i] = yerr;
      }
    }
    else if ( yout != NULL ) {
      for (i = 0; i < nout; i++) {
        gsl_bspline_eval(xout[i], B, bw);
        gsl_multifit_linear_est(B, c, cov, &yi, &yerr);
        yout[i] = yi;
        if (yout_err != NULL) yout_err[i] = yerr;
      }
    }
  }

  gsl_bspline_free(bw);
  gsl_matrix_free(dB);
  gsl_matrix_free(dB_nz);
  gsl_vector_free(B);
  gsl_matrix_free(X);
  gsl_vector_free(c);
  gsl_matrix_free(cov);
  gsl_multifit_linear_free(mw);
}
