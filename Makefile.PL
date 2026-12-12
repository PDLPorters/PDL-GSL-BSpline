use PDL::Core::Dev;
use ExtUtils::MakeMaker;

sub get_gsl_libs {
  my $lib = (`gsl-config --libs` or
	  warn "\tno GSL link info (libgsl probably not available)\n");
  my $inc = (`gsl-config --cflags` or
	  warn "\tno GSL include info (libgsl probably not available)\n\n");
  chomp $lib; chomp $inc;
  print "Lib: $lib\nInc: $inc\n";
  ($inc,$lib);
}

($GSL_includes, $GSL_libs)  = get_gsl_libs();

$package = ["bspline.pd",Bspline,PDL::GSL::Bspline];
%hash = pdlpp_stdargs($package);

$hash{VERSION_FROM} = 'bspline.pd';
$hash{ABSTRACT_FROM} = 'bspline.pd';
$hash{LICENSE} = 'perl';
$hash{AUTHOR} = 'John Lapeyre <jlapeyre@cpan.org>';
push @{$hash{LIBS}}, $GSL_libs;
$hash{INC} .= " $GSL_includes";
$hash{OBJECT} .= ' bspline_pdl$(OBJ_EXT)';
$hash{PREREQ_PM}  = {
    "PDL" => 0,
};

sub MY::postamble {pdlpp_postamble($package)};

WriteMakefile( %hash );
