#include <gsl/gsl_errno.h>

#define GSLERR(x,y) \
  { \
    pdl_gsl_bspline_errno = GSL_SUCCESS; \
    char *reason = "", *comma = ""; \
    int status = x y; \
    if (status == GSL_SUCCESS && pdl_gsl_bspline_errno != GSL_SUCCESS) { \
      status = pdl_gsl_bspline_errno; \
      reason = pdl_gsl_bspline_errstr; \
      comma = ", "; \
    } else { \
    } \
    if (status != GSL_SUCCESS) \
      return PDL->make_error(PDL_EUSERERROR, "Error in %s: %s%s%s", #x, gsl_strerror(status), comma, reason); \
  }
