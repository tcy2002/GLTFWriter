#include <vector>
#include <string>
#include "gltf_writer.h"
#include "default_mesh.h"

int main() {
    GltfWriter writer;
    Mesh box = simple_viewer::_cube_mesh;
    Mesh box_diff = simple_viewer::_cube_mesh;
    for (auto& v : box_diff.vertices) {
        v.normal = Vector3::Zero();
    }
    Mesh sphere = simple_viewer::_sphere_mesh;
    auto id2 = writer.addMesh(sphere, "sphere");
    auto id1 = writer.addMeshDeformable(box, { box_diff }, { 0 }, "deformable_box");
    writer.addAnimation(id2, Vector3(2, 0, 0), Quaternion(1, 0, 0, 0), 0);
    writer.addAnimation(id2, Vector3(3, 0, 0), Quaternion(1, 0, 0, 0), 1);
    writer.addAnimationDeformable(id1, Vector3(0, 0, 0), Quaternion(1, 0, 0, 0), 0, {0});
    writer.addAnimationDeformable(id1, Vector3(0, 0, 0), Quaternion(1, 0, 0, 0), 1, {1});
    writer.download("../test.glb");

    return 0;
}