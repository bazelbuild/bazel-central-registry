#include <BRepMesh_IncrementalMesh.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRep_Tool.hxx>
#include <IFSelect_ReturnStatus.hxx>
#include <NCollection_Sequence.hxx>
#include <Poly_Triangulation.hxx>
#include <Quantity_Color.hxx>
#include <STEPCAFControl_Reader.hxx>
#include <STEPCAFControl_Writer.hxx>
#include <TDF_Label.hxx>
#include <TDocStd_Document.hxx>
#include <TopAbs_ShapeEnum.hxx>
#include <TopExp_Explorer.hxx>
#include <TopLoc_Location.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Shape.hxx>
#include <XCAFApp_Application.hxx>
#include <XCAFDoc_ColorTool.hxx>
#include <XCAFDoc_ColorType.hxx>
#include <XCAFDoc_DocumentTool.hxx>
#include <XCAFDoc_ShapeTool.hxx>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>

int main() {
  const TopoDS_Shape box = BRepPrimAPI_MakeBox(10.0, 20.0, 30.0).Shape();

  occ::handle<XCAFApp_Application> app = XCAFApp_Application::GetApplication();
  occ::handle<TDocStd_Document> write_doc;
  app->NewDocument("MDTV-XCAF", write_doc);

  occ::handle<XCAFDoc_ShapeTool> write_shape_tool =
      XCAFDoc_DocumentTool::ShapeTool(write_doc->Main());
  occ::handle<XCAFDoc_ColorTool> write_color_tool =
      XCAFDoc_DocumentTool::ColorTool(write_doc->Main());

  const TDF_Label shape_label = write_shape_tool->AddShape(box, false);
  const Quantity_Color expected_color(0.2, 0.5, 0.8, Quantity_TOC_RGB);
  write_color_tool->SetColor(shape_label, expected_color, XCAFDoc_ColorGen);

  std::filesystem::path tmp_dir;
  if (const char* test_tmpdir = std::getenv("TEST_TMPDIR");
      test_tmpdir != nullptr && test_tmpdir[0] != '\0') {
    tmp_dir = test_tmpdir;
  } else {
    tmp_dir = std::filesystem::temp_directory_path();
  }
  const std::string step_path = (tmp_dir / "step_xcaf_test_box.stp").string();

  STEPCAFControl_Writer writer;
  writer.SetColorMode(true);
  if (!writer.Transfer(write_doc, STEPControl_AsIs)) {
    std::fprintf(stderr, "STEPCAFControl_Writer::Transfer failed\n");
    return 1;
  }
  if (writer.Write(step_path.c_str()) != IFSelect_RetDone) {
    std::fprintf(stderr, "STEPCAFControl_Writer::Write failed for %s\n",
                 step_path.c_str());
    return 1;
  }

  occ::handle<TDocStd_Document> read_doc;
  app->NewDocument("MDTV-XCAF", read_doc);

  STEPCAFControl_Reader reader;
  reader.SetColorMode(true);
  if (reader.ReadFile(step_path.c_str()) != IFSelect_RetDone) {
    std::fprintf(stderr, "STEPCAFControl_Reader::ReadFile failed for %s\n",
                 step_path.c_str());
    return 1;
  }
  if (!reader.Transfer(read_doc)) {
    std::fprintf(stderr, "STEPCAFControl_Reader::Transfer failed\n");
    return 1;
  }

  occ::handle<XCAFDoc_ShapeTool> read_shape_tool =
      XCAFDoc_DocumentTool::ShapeTool(read_doc->Main());
  occ::handle<XCAFDoc_ColorTool> read_color_tool =
      XCAFDoc_DocumentTool::ColorTool(read_doc->Main());

  NCollection_Sequence<TDF_Label> free_labels;
  read_shape_tool->GetFreeShapes(free_labels);
  if (free_labels.IsEmpty()) {
    std::fprintf(stderr, "expected at least one free shape in STEP document\n");
    return 1;
  }

  const TopoDS_Shape read_shape = read_shape_tool->GetOneShape();
  int faces = 0;
  for (TopExp_Explorer it(read_shape, TopAbs_FACE); it.More(); it.Next()) {
    ++faces;
  }
  if (faces != 6) {
    std::fprintf(stderr, "expected 6 faces after STEP round-trip, got %d\n",
                 faces);
    return 1;
  }

  Quantity_Color actual_color;
  bool found_color =
      read_color_tool->GetColor(free_labels.First(), XCAFDoc_ColorGen,
                                actual_color) ||
      read_color_tool->GetColor(free_labels.First(), XCAFDoc_ColorSurf,
                                actual_color) ||
      read_color_tool->GetColor(read_shape, XCAFDoc_ColorGen, actual_color) ||
      read_color_tool->GetColor(read_shape, XCAFDoc_ColorSurf, actual_color);
  if (!found_color) {
    std::fprintf(stderr, "expected XCAF color after STEP round-trip\n");
    return 1;
  }
  constexpr double kColorTol = 1e-2;
  if (std::fabs(actual_color.Red() - expected_color.Red()) > kColorTol ||
      std::fabs(actual_color.Green() - expected_color.Green()) > kColorTol ||
      std::fabs(actual_color.Blue() - expected_color.Blue()) > kColorTol) {
    std::fprintf(stderr,
                 "color mismatch: expected (%.3f, %.3f, %.3f), got (%.3f, "
                 "%.3f, %.3f)\n",
                 expected_color.Red(), expected_color.Green(),
                 expected_color.Blue(), actual_color.Red(),
                 actual_color.Green(), actual_color.Blue());
    return 1;
  }

  BRepMesh_IncrementalMesh mesher(read_shape, 0.5);
  int total_triangles = 0;
  for (TopExp_Explorer it(read_shape, TopAbs_FACE); it.More(); it.Next()) {
    TopLoc_Location loc;
    occ::handle<Poly_Triangulation> tri =
        BRep_Tool::Triangulation(TopoDS::Face(it.Current()), loc);
    if (!tri.IsNull()) {
      total_triangles += tri->NbTriangles();
    }
  }
  if (total_triangles <= 0) {
    std::fprintf(stderr, "expected > 0 mesh triangles, got %d\n",
                 total_triangles);
    return 1;
  }

  return 0;
}
