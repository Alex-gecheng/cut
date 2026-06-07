#include <igl/PI.h>
#include <igl/comb_cross_field.h>
#include <igl/comb_frame_field.h>
#include <igl/compute_frame_field_bisectors.h>
#include <igl/cross_field_mismatch.h>
#include <igl/cut_mesh_from_singularities.h>
#include <igl/find_cross_field_singularities.h>
#include <igl/local_basis.h>
#include <igl/readOBJ.h>
#include <igl/rotate_vectors.h>
#include <igl/writeOBJ.h>
#include <igl/copyleft/comiso/miq.h>
#include <igl/copyleft/comiso/nrosy.h>

#include <Eigen/Core>

#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
  using namespace Eigen;

  const std::string input_path = argc > 1 ? argv[1] : "../data/bunny_10k.obj";
  const std::string output_path = argc > 2 ? argv[2] : "../data/bunny_10k_uv.obj";

  MatrixXd V;
  MatrixXi F;
  if(!igl::readOBJ(input_path, V, F))
  {
    std::cerr << "Failed to read input OBJ: " << input_path << std::endl;
    return 1;
  }
  if(F.cols() != 3)
  {
    std::cerr << "MIQ expects a triangle mesh, but faces have "
              << F.cols() << " vertices." << std::endl;
    return 1;
  }

  std::cout << "Read " << V.rows() << " vertices and " << F.rows()
            << " triangles from " << input_path << std::endl;

  VectorXi b(1);
  b << 0;
  MatrixXd bc(1, 3);
  bc << 1, 0, 0;

  MatrixXd X1;
  VectorXd S;
  igl::copyleft::comiso::nrosy(
    V, F, b, bc, VectorXi(), VectorXd(), MatrixXd(), 4, 0.5, X1, S);

  MatrixXd B1;
  MatrixXd B2;
  MatrixXd B3;
  igl::local_basis(V, F, B1, B2, B3);
  MatrixXd X2 = igl::rotate_vectors(
    X1, VectorXd::Constant(1, igl::PI / 2.0), B1, B2);

  MatrixXd BIS1;
  MatrixXd BIS2;
  igl::compute_frame_field_bisectors(V, F, X1, X2, BIS1, BIS2);

  MatrixXd BIS1_combed;
  MatrixXd BIS2_combed;
  igl::comb_cross_field(V, F, BIS1, BIS2, BIS1_combed, BIS2_combed);

  Matrix<int, Dynamic, 3> MMatch;
  igl::cross_field_mismatch(V, F, BIS1_combed, BIS2_combed, true, MMatch);

  Matrix<int, Dynamic, 1> isSingularity;
  Matrix<int, Dynamic, 1> singularityIndex;
  igl::find_cross_field_singularities(
    V, F, MMatch, isSingularity, singularityIndex);

  Matrix<int, Dynamic, 3> Seams;
  igl::cut_mesh_from_singularities(V, F, MMatch, Seams);

  MatrixXd X1_combed;
  MatrixXd X2_combed;
  igl::comb_frame_field(
    V, F, X1, X2, BIS1_combed, BIS2_combed, X1_combed, X2_combed);

  MatrixXd UV;
  MatrixXi FUV;
  igl::copyleft::comiso::miq(
    V,
    F,
    X1_combed,
    X2_combed,
    MMatch,
    isSingularity,
    Seams,
    UV,
    FUV,
    50.0,
    5.0,
    false,
    0.0,
    5,
    true);

  const MatrixXd empty_normals;
  const MatrixXi empty_normal_faces;
  if(!igl::writeOBJ(output_path, V, F, empty_normals, empty_normal_faces, UV, FUV))
  {
    std::cerr << "Failed to write output OBJ: " << output_path << std::endl;
    return 1;
  }

  std::cout << "Wrote UV OBJ with " << UV.rows() << " texture coordinates to "
            << output_path << std::endl;
  return 0;
}
