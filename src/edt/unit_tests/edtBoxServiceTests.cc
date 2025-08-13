#include "layLayoutView.h"
#include "layObjectInstPath.h"
#include "edtServiceImpl.h"
#include "tlUnitTest.h"

TEST(box_creation)
{
  db::Manager manager;
  lay::LayoutView view(&manager, true, 0);

  db::Layout *layout = new db::Layout();
  layout->dbu(1.0);
  db::LayerProperties lp; lp.layer = 1; lp.datatype = 0; layout->insert_layer(lp);
  layout->add_cell("TOP");
  lay::LayoutHandle *handle = new lay::LayoutHandle(layout, "");
  unsigned int cv_index = view.add_layout(handle, true, true);

  edt::BoxService *svc = view.get_plugin<edt::BoxService>();
  EXPECT(svc != nullptr);

  db::DPoint start(0.0, 0.0);
  db::DPoint end(10.0, 20.0);
  svc->do_begin_edit(start);
  svc->do_mouse_move(end);
  svc->do_mouse_click(end);
  svc->do_finish_edit();

  lay::LayerPropertiesConstIterator cl = view.current_layer();
  EXPECT(!cl.is_null());
  const lay::CellView &cv = view.cellview(cv_index);
  db::Cell *cell = cv.cell();
  EXPECT(cell != nullptr);
  unsigned int layer_index = cl->layer_index();
  const db::Shapes &shapes = cell->shapes(layer_index);
  EXPECT_EQ(shapes.size(), 1u);
  db::ShapeIterator it = shapes.begin(db::ShapeIterator::Boxes);
  EXPECT(!it.at_end());
  db::Box box = it->box();
  EXPECT_EQ(box, db::Box(0, 0, 10, 20));
}
