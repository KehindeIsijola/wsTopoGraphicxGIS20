#include "Legend.h"
#include "../ItemMouseEventArgs.h"
#include "../LegendBox.h"
#include "DrawLegendItemArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Linq;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		Legend::Legend()
		{
			_rootNodes = gcnew List<ILegendItem^>();
			_icoChecked = Images->Checked;
			_icoUnchecked = Images::Unchecked;
			_contextMenu = gcnew ContextMenu();
			_selection = gcnew List<LegendBox^>();
			_editBox = gcnew TextBox();
			_editBox->Parent = this;
			_editBox->Visible = false;
			_editBox->LostFocus += _editBox_LostFocus;
			_indentation = 30;
			ScrollingControl::BackColor = Color::White;
			SelectionFontColor = Color::Black;
			SelectionHighlight = Color::FromArgb(215, 238, 252);

		}

		void Legend::_tabColorDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_editCategory->LowColor = _tabColorDialog->StartColor;
			_editCategory->HighColor = _tabColorDialog->EndColor;
			ILegendItem ^test = _editCategory->GetParentItem();
			IRasterLayer ^rl = dynamic_cast<IRasterLayer^>(test);
			if (rl != nullptr)
			{
				rl->WriteBitmap();
			}
		}

		void Legend::_editBox_LostFocus(Object ^sender, EventArgs ^e)
		{
			HideEditBox();
		}

		void Legend::HideEditBox()
		{
			if (_editBox->Visible && _ignoreHide == false)
			{
				_ignoreHide = true;
				_previousMouseDown->Item->LegendText = _editBox->Text;
				_previousMouseDown = nullptr;
				_editBox->Visible = false;
				_editBox->Text = "";
				_ignoreHide = false;
				IsInitialized = false;
				Invalidate();
			}
		}

		void Legend::ClearSelection()
		{
			for each (LegendBox ^lb in _selection)
			{
				lb->Item->IsSelected = false;
			}
			_selection->Clear();
			IsInitialized = false;
			Invalidate();
		}

		void Legend::AddMapFrame(IFrame ^mapFrame)
		{
			mapFrame->IsSelected = true;
			if (!_rootNodes->Contains(mapFrame))
			{
				OnIncludeMapFrame(mapFrame);
			}
			_rootNodes->Add(mapFrame);
			IsInitialized = false;
			Invalidate();

		}

		void Legend::OnIncludeMapFrame(IFrame ^mapFrame)
		{
			mapFrame->ItemChanged += mapFrame_ItemChanged;
			mapFrame->Layers.LayerSelected += Layers_LayerSelected;
		}

		void Legend::OnExcludeMapFrame(IFrame ^mapFrame)
		{
			mapFrame->ItemChanged += mapFrame_ItemChanged;
			mapFrame->Layers.LayerSelected += Layers_LayerSelected;
		}

		void Legend::RemoveMapFrame(IFrame ^mapFrame, bool preventRefresh)
		{
			_rootNodes->Remove(mapFrame);
			if (_rootNodes->Contains(mapFrame) == false)
			{
				OnExcludeMapFrame(mapFrame);
			}
			if (preventRefresh)
			{
				return;
			}
			IsInitialized = false;
			Invalidate();

		}

		void Legend::Layers_LayerSelected(Object ^sender, LayerEventArgs ^e)
		{

			ClearSelection();
			LegendBox ^lb = BoxFromItem(e->Layer);
			e->Layer->IsSelected = true;
			if (lb == nullptr)
			{
				return;
			}
			_selection->Add(lb);
		}

		void Legend::RefreshNodes()
		{
			// do any code that needs to happen if content changes
			IsInitialized = false;
			Invalidate();
		}

		Brush ^Legend::HighlightBrush(Rectangle ^box)
		{
			float med = _selectionHighlight->GetBrightness();
			float bright = med + 0.05f;
			if (bright > 1.0f)
			{
				bright = 1.0f;
			}
			float dark = med - 0.05f;
			if (dark < 0.0f)
			{
				dark = 0.0f;
			}
			Color ^brtCol = Global::ColorFromHSL(_selectionHighlight->GetHue(), _selectionHighlight->GetSaturation(), bright);
			Color ^drkCol = Global::ColorFromHSL(_selectionHighlight->GetHue(), _selectionHighlight->GetSaturation(), dark);
			return gcnew System::Drawing::Drawing2D::LinearGradientBrush(box, brtCol, drkCol, System::Drawing::Drawing2D::LinearGradientMode::Vertical);
		}

		List<ILegendItem^> ^Legend::RootNodes::get()
		{
			return _rootNodes;
		}

		void Legend::RootNodes::set(List<ILegendItem^> ^value)
		{
			_rootNodes = value;
		}

		int Legend::Indentation::get()
		{
			return _indentation;
		}

		void Legend::Indentation::set(int value)
		{
			_indentation = value;
		}

		int Legend::ItemHeight::get()
		{
			if (Font->Height < 20)
			{
				return 20;
			}
			return Font->Height + 4;
		}

		Color ^Legend::SelectionFontColor::get()
		{
			return _selectionFontColor;
		}

		void Legend::SelectionFontColor::set(Color ^value)
		{
			_selectionFontColor = value;
			if (_selectionFontBrush != nullptr)
			{
				delete _selectionFontBrush;
			}
			_selectionFontBrush = gcnew SolidBrush(_selectionFontColor);
			IsInitialized = false;
		}

		Color ^Legend::SelectionHighlight::get()
		{
			return _selectionHighlight;
		}

		void Legend::SelectionHighlight::set(Color ^value)
		{

			_selectionHighlight = value;
			if (_highlightBorderPen != nullptr)
			{
				delete _highlightBorderPen;
			}
			float med = _selectionHighlight->GetBrightness();
			float border = med - .25f;
			if (border < 0.0f)
			{
				border = 0.0f;
			}
			_highlightBorderPen = gcnew Pen(Global::ColorFromHSL(_selectionHighlight->GetHue(), _selectionHighlight->GetSaturation(), border));

		}

		void Legend::OnMouseDoubleClick(MouseEventArgs ^e)
		{
			_wasDoubleClick = true;
			Point ^loc = gcnew Point(e->X + ControlRectangle->X, e->Location.Y + ControlRectangle->Top);
			for each (LegendBox ^lb in _legendBoxes)
			{
				if (!lb->Bounds->Contains(loc))
				{
					continue;
				}
				ILineCategory ^lc = dynamic_cast<ILineCategory^>(lb->Item);
				if (lc != nullptr)
				{
					DetailedLineSymbolDialog ^lsDialog = gcnew DetailedLineSymbolDialog(lc->Symbolizer);
					lsDialog->ShowDialog();
					ILineSymbolizer ^sel = lc->Symbolizer.Copy();
					sel->SetFillColor(Color::Cyan);
					lc->SelectionSymbolizer = sel;
				}
				IPointCategory ^pc = dynamic_cast<IPointCategory^>(lb->Item);
				if (pc != nullptr)
				{
					DetailedPointSymbolDialog ^dlg = gcnew DetailedPointSymbolDialog(pc->Symbolizer);
					dlg->ShowDialog();
					IPointSymbolizer ^ps = pc->Symbolizer.Copy();
					ps->SetFillColor(Color::Cyan);
					pc->SelectionSymbolizer = ps;
				}
				IPolygonCategory ^polyCat = dynamic_cast<IPolygonCategory^>(lb->Item);
				if (polyCat != nullptr)
				{
					DetailedPolygonSymbolDialog ^dlg = gcnew DetailedPolygonSymbolDialog(polyCat->Symbolizer);
					dlg->ShowDialog();
					IPolygonSymbolizer ^ps = polyCat->Symbolizer.Copy();
					ps->SetFillColor(Color::Cyan);
					ps->OutlineSymbolizer.SetFillColor(Color::DarkCyan);
					polyCat->SelectionSymbolizer = ps;
				}
				IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(lb->Item);
				if (fl != nullptr)
				{
					FeatureLayerDialog ^layDialog = gcnew FeatureLayerDialog(fl);
					layDialog->ShowDialog();
				}
				IRasterLayer ^rl = dynamic_cast<IRasterLayer^>(lb->Item);
				if (rl != nullptr)
				{
					RasterLayerDialog ^dlg = gcnew RasterLayerDialog(rl);
					dlg->ShowDialog();
				}
				IColorCategory ^cb = dynamic_cast<IColorCategory^>(lb->Item);
				if (cb != nullptr)
				{
					_tabColorDialog = gcnew TabColorDialog();
					_tabColorDialog->ChangesApplied += gcnew EventHandler(this, &Legend::_tabColorDialog_ChangesApplied);
					_tabColorDialog->StartColor = cb->LowColor;
					_tabColorDialog->EndColor = cb->HighColor;
					_editCategory = cb;
					_tabColorDialog->ShowDialog(this);
				}
			}
			ScrollingControl::OnMouseDoubleClick(e);
		}

		void Legend::OnInitialize(PaintEventArgs ^e)
		{
			// draw standard background image to buffer
			ScrollingControl::OnInitialize(e);
			PointF ^topLeft = gcnew Point(0, 0);
			if (_rootNodes == nullptr || _rootNodes->Count == 0)
			{
				return;
			}
			_legendBoxes = gcnew List<LegendBox^>();
			for each (ILegendItem ^item in _rootNodes)
			{
				DrawLegendItemArgs ^args = gcnew DrawLegendItemArgs(e->Graphics, item, ClientRectangle, topLeft);
				OnInitializeItem(args);
				topLeft->Y += SizeItem(safe_cast<int>(topLeft->X), item, e->Graphics)->Height;
			}

		}

		void Legend::OnDraw(PaintEventArgs ^e)
		{
			ScrollingControl::OnDraw(e);

			if (_isDragging)
			{
				if (_previousLine->IsEmpty == false)
				{
					e->Graphics.DrawLine(Pens::Black, _previousLine->X, _previousLine->Y + 2, _previousLine->Right, _previousLine->Y + 2);
				}
			}

		}

		IProgressHandler ^Legend::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void Legend::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		PointF ^Legend::OnInitializeItem(DrawLegendItemArgs ^e)
		{
			PointF ^topLeft = e->TopLeft;
			PointF ^tempTopLeft = topLeft;
			if (topLeft->Y > ControlRectangle->Bottom)
			{
				return topLeft; // drawing would be below the screen
			}
			if (topLeft->Y > ControlRectangle->Top - ItemHeight)
			{
				// Draw the item itself
				// Point tl = new Point((int)topLeft.X, (int)topLeft.Y);
				LegendBox ^itemBox = gcnew LegendBox();
				_legendBoxes->Add(itemBox);
				itemBox->Item = e->Item;
				itemBox->Bounds = gcnew Rectangle(0, safe_cast<int>(topLeft->Y), Width, ItemHeight);
				itemBox->Indent = safe_cast<int>(topLeft->X) / _indentation;


				DrawPlusMinus(e->Graphics, tempTopLeft, itemBox);

				int ih = ItemHeight;

				if (e->Item->LegendSymbolMode == SymbolModes::Symbol)
				{
					Size ^s = e->Item->GetLegendSymbolSize();
					if (s->Height > ih)
					{
						tempTopLeft->Y += 3;
					}
				}
				if (e->Item->LegendSymbolMode == SymbolModes::Symbol || e->Item->LegendSymbolMode == SymbolModes::GroupSymbol)
				{
					DrawSymbol(e->Graphics, tempTopLeft, itemBox);
				}

				if (e->Item->LegendSymbolMode == SymbolModes::Checkbox)
				{
					DrawCheckBoxes(e->Graphics, tempTopLeft, itemBox);
				}


				int width = safe_cast<int>(e->Graphics->MeasureString(e->Item->LegendText, Font)->Width);
				int dY = 0;
				if (e->Item->LegendSymbolMode == SymbolModes::Symbol)
				{
					Size ^s = e->Item->GetLegendSymbolSize();
					if (s->Height > ih)
					{
						dY = (s->Height - ih) / 2;
					}
					tempTopLeft->Y += dY;
				}
				tempTopLeft->Y += (ih - Font->Height) / safe_cast<float>(2);

				itemBox->Textbox = gcnew Rectangle(safe_cast<int>(tempTopLeft->X), safe_cast<int>(topLeft->Y) + dY, width, ItemHeight);
				if (itemBox->Item->IsSelected)
				{
					if (_selection->Contains(itemBox) == false)
					{
						_selection->Add(itemBox);
					}
					Rectangle ^innerBox = itemBox->Textbox;
					innerBox->Inflate(-1, -1);
					Brush ^b = HighlightBrush(innerBox);
					e->Graphics->FillRectangle(b, innerBox);
					delete b;

					Global::DrawRoundedRectangle(e->Graphics, _highlightBorderPen, itemBox->Textbox);

					e->Graphics->DrawString(e->Item->LegendText, Font, _selectionFontBrush, tempTopLeft);
				}
				else
				{

					e->Graphics->DrawString(e->Item->LegendText, Font, Brushes::Black, tempTopLeft);

				}
			}
			int h = ItemHeight;
			if (e->Item->LegendSymbolMode == SymbolModes::Symbol)
			{
				Size ^s = e->Item->GetLegendSymbolSize();
				if (s->Height > h)
				{
					h = s->Height + 6;
				}
			}
			topLeft->Y += h;

			if (e->Item->IsExpanded)
			{
				topLeft->X += _indentation;
				if (e->Item->LegendItems != nullptr)
				{
					List<ILegendItem^> ^items = e->Item->LegendItems.ToList();
					if (dynamic_cast<IGroup^>(e->Item) != nullptr)
					{
						items->Reverse(); // reverse layers because of drawing order, don't bother reversing categories.
					}
					for each (ILegendItem ^item in items)
					{
						DrawLegendItemArgs ^args = gcnew DrawLegendItemArgs(e->Graphics, item, e->ClipRectangle, topLeft);
						topLeft = OnInitializeItem(args);
						if (topLeft->Y > ControlRectangle->Bottom)
						{
							break;
						}
					}

				}
				topLeft->X -= _indentation;
			}
			return topLeft;
		}

		void Legend::OnHorizontalScroll(Object ^sender, ScrollEventArgs ^e)
		{
			HideEditBox();
			ScrollingControl::OnHorizontalScroll(sender, e);
		}

		void Legend::OnVerticalScroll(Object ^sender, ScrollEventArgs ^e)
		{
			HideEditBox();
			ScrollingControl::OnVerticalScroll(sender, e);
		}

		void Legend::OnMouseDown(MouseEventArgs ^e)
		{

			HideEditBox();
			if (_legendBoxes == nullptr || _legendBoxes->Count == 0)
			{
				return;
			}
			Point ^loc = gcnew Point(e->X + ControlRectangle->X, e->Location.Y + ControlRectangle->Top);
			for each (LegendBox ^box in _legendBoxes)
			{
				if (box->Bounds->Contains(loc))
				{
					ItemMouseEventArgs ^args = gcnew ItemMouseEventArgs(e, box);
					DoItemMouseDown(args);
				}
			}
			ScrollingControl::OnMouseDown(e);
		}

		void Legend::OnMouseUp(MouseEventArgs ^e)
		{
			Point ^loc = gcnew Point(e->X + ControlRectangle->X, e->Location.Y + ControlRectangle->Top);
			if (!_wasDoubleClick)
			{
				for each (LegendBox ^box in _legendBoxes)
				{
					if (!box->Bounds->Contains(loc))
					{
						continue;
					}
					ItemMouseEventArgs ^args = gcnew ItemMouseEventArgs(e, box);
					DoItemMouseUp(args);
				}
			}


			if (_isDragging && _dragItem != nullptr)
			{
				if (_dragTarget != nullptr && _dragTarget->Item != _dragItem->Item)
				{
					ILegendItem ^potentialParent = _dragTarget->Item->GetValidContainerFor(_dragItem->Item);
					if (potentialParent != nullptr)
					{
						potentialParent->ParentMapFrame().Layers.SuspendEvents();

						// A dragable container must be a group, and the item must be a layer.
						ILayer ^lyr = dynamic_cast<ILayer^>(_dragItem->Item);
						if (lyr != nullptr)
						{
							IGroup ^grp = dynamic_cast<IGroup^>(_dragItem->Item->GetParentItem());
							if (grp != nullptr)
							{
								grp->Layers->Remove(lyr);
							}
							int index = _dragTarget->Item->InsertIndex(_dragItem->Item);
							if (index == -1)
							{
								index = 0;
							}
							grp = dynamic_cast<IGroup^>(potentialParent);
							if (grp != nullptr)
							{
								grp->Layers->Insert(index, lyr);
							}
						}
						potentialParent->ParentMapFrame().Layers.ResumeEvents();
						OnOrderChanged();
					}
				}
				Cursor = Cursors::Arrow;
				_isDragging = false;
				Invalidate();
			}
			_wasDoubleClick = false;

			ScrollingControl::OnMouseUp(e);
		}

		void Legend::OnItemMouseUp(ItemMouseEventArgs ^e)
		{
			ItemMouseUp(this, e);
		}

		void Legend::OnMouseMove(MouseEventArgs ^e)
		{
			if (_legendBoxes == nullptr)
			{
				return;
			}
			bool cursorHandled = false;
			LegendBox ^currentBox = nullptr;
			Point ^loc = gcnew Point(e->X + ControlRectangle->X, e->Location.Y + ControlRectangle->Top);
			for each (LegendBox ^box in _legendBoxes)
			{
				if (box->Bounds->Contains(loc))
				{
					currentBox = box;
					ItemMouseEventArgs ^args = gcnew ItemMouseEventArgs(e, box);
					DoItemMouseMove(args);
				}
			}
			if (_isDragging)
			{
				_dragTarget = nullptr;
				if (currentBox != nullptr)
				{
					_dragTarget = currentBox;
				}
				if (ClientRectangle->Contains(e->Location))
				{
					if (currentBox == nullptr)
					{
						_dragTarget = BottomBox;
					}
				}
				if (_previousLine->IsEmpty == false)
				{
					Invalidate(_previousLine);
				}
				_previousLine = Rectangle::Empty;

				if (_dragTarget != nullptr && _dragItem != nullptr && _dragTarget != _dragItem)
				{
					LegendBox ^boxOverLine;
					int left = 0;
					LegendBox ^container = BoxFromItem(_dragTarget->Item->GetValidContainerFor(_dragItem->Item));
					if (container != nullptr)
					{
						left = (container->Indent + 1) * _indentation;
					}
					if (_dragTarget->Item->CanReceiveItem(_dragItem->Item))
					{
						boxOverLine = _dragTarget;
					}
					else
					{
						boxOverLine = BoxFromItem(_dragTarget->Item->BottomMember());
					}
					if (boxOverLine == nullptr)
					{
						_previousLine = Rectangle::Empty;
						Cursor = Cursors::No;
						cursorHandled = true;
					}
					else
					{
						_previousLine = gcnew Rectangle(left, boxOverLine->Bounds->Bottom, Width - left, 4);
						Cursor = Cursors::Hand;
						cursorHandled = true;
						Invalidate(_previousLine);
					}
				}
				if (cursorHandled == false)
				{
					Cursor = Cursors::No;
					cursorHandled = true;
				}
			}
			if (cursorHandled == false)
			{
				Cursor = Cursors::Arrow;
			}
			ScrollingControl::OnMouseMove(e);
		}

		void Legend::OnItemMouseDown(ItemMouseEventArgs ^e)
		{
			ItemMouseDown(this, e);
		}

		void Legend::OnItemMouseMove(ItemMouseEventArgs ^e)
		{
			ItemMouseMove(this, e);
		}

		void Legend::OnOrderChanged()
		{
			OrderChanged(this, gcnew EventArgs());
		}

		void Legend::DoItemMouseMove(ItemMouseEventArgs ^e)
		{
			OnItemMouseMove(e);
		}

		void Legend::DoItemMouseUp(ItemMouseEventArgs ^e)
		{
			Point ^loc = gcnew Point(e->X + ControlRectangle->X, e->Location.Y + ControlRectangle->Top);
			if (e->Button == MouseButtons->Left)
			{
				if (e->ItemBox->Item->LegendSymbolMode == SymbolModes::Checkbox)
				{
					if (e->ItemBox->CheckBox->Contains(loc))
					{
						IRenderableLegendItem ^rendItem = dynamic_cast<IRenderableLegendItem^>(e->ItemBox->Item);
						if (rendItem != nullptr)
						{
							// force a re-draw in the case where we are talking about layers.
							rendItem->IsVisible = !rendItem->IsVisible;
						}
						else
						{
							e->ItemBox->Item->Checked = !e->ItemBox->Item->Checked;
						}
						CheckBoxMouseUp(this, e);
						IsInitialized = false;
						Invalidate();
					}
				}
				if (e->ItemBox->Textbox->Contains(loc))
				{
					if (e->ItemBox == _previousMouseDown)
					{

						_isDragging = false;
						// Edit via text box
						_editBox->Left = e->ItemBox->Textbox->Left;
						_editBox->Width = e->ItemBox->Textbox->Width + 10;
						_editBox->Top = e->ItemBox->Bounds->Top;
						_editBox->Height = e->ItemBox->Bounds->Height;
						_editBox->SelectedText = e->ItemBox->Item->LegendText;
						_editBox->Font = Font;
						_editBox->Visible = true;
					}

				}



			}
			if (e->Button == MouseButtons::Right)
			{
				if (e->ItemBox->Item->ContextMenuItems == nullptr)
				{
					return;
				}
				for each (MenuItem ^mi in e->ItemBox->Item->ContextMenuItems)
				{
					_contextMenu->MenuItems->Add(mi);
				}
				_contextMenu->Show(this, e->Location);
				_contextMenu->MenuItems->Clear();
			}
		}

		void Legend::DoItemMouseDown(ItemMouseEventArgs ^e)
		{
			Point ^loc = gcnew Point(e->X + ControlRectangle->X, e->Location.Y + ControlRectangle->Top);
			// Toggle expansion
			if (e->ItemBox->ExpandBox->Contains(loc))
			{
				e->ItemBox->Item->IsExpanded = !e->ItemBox->Item->IsExpanded;
				ExpandBoxMouseDown(this, e);
				IsInitialized = false;
				SizePage();
				ResetScroll();
				Invalidate();
				return;
			}

			if (e->ItemBox->Item->IsSelected)
			{
				// if we are already selected, prepare to edit in textbox
				_previousMouseDown = e->ItemBox;

				// Start dragging
				if (e->Button == MouseButtons->Left)
				{
					_isDragging = true;
					ILegendItem ^li = e->ItemBox->Item;
					while (li != nullptr && dynamic_cast<ILayer^>(li) == nullptr)
					{
						li = li->GetParentItem();
					}
					ILayer ^lyr = dynamic_cast<ILayer^>(li);
					if (lyr != nullptr)
					{
						_dragItem = BoxFromItem(lyr);
					}
					else
					{
						_isDragging = false;
					}
				}

			}
			else
			{
				// Check for textbox clicking
				if (e->ItemBox->Textbox->Contains(loc))
				{


					if (ModifierKeys != Keys->Shift)
					{
						ClearSelection();
					}
					e->ItemBox->Item->IsSelected = true;
					_selection->Add(e->ItemBox);
					IsInitialized = false;
					Invalidate();
					//return;

				}
			}



		}

		void Legend::DrawSymbol(Graphics ^g, PointF ^%topLeft, LegendBox ^itemBox)
		{
			ILegendItem ^item = itemBox->Item;
			// Align symbols so that their right side is about 20 pixels left
			// of the top-left X, but allow up to 128x128 sized symbols
			Size ^s = item->GetLegendSymbolSize();
			int h = s->Height;
			if (h < 1)
			{
				h = 1;
			}
			if (h > 128)
			{
				h = 128;
			}
			int w = s->Width;
			if (w < 1)
			{
				w = 1;
			}
			if (w > 128)
			{
				w = 128;
			}


			int tH = ItemHeight;
			int x = safe_cast<int>(topLeft->X) + tH - w;
			int y = safe_cast<int>(topLeft->Y);
			if (tH > h)
			{
				y += (tH - h) / 2;
			}
			Rectangle ^box = gcnew Rectangle(x, y, w, h);
			itemBox->SymbolBox = box;
			item->LegendSymbol_Painted(g, box);
			topLeft->X += tH + 6;

		}

		void Legend::DrawPlusMinus(Graphics ^g, PointF ^%topLeft, LegendBox ^itemBox)
		{
			ILegendItem ^item = itemBox->Item;
			if (item == nullptr)
			{
				return;
			}
			if (item->LegendSymbolMode == SymbolModes::Symbol)
			{
				return; // don't allow symbols to expand
			}
			Point ^tl = gcnew Point(safe_cast<int>(topLeft->X), safe_cast<int>(topLeft->Y));
			tl->Y += (ItemHeight - 8) / 2;
			tl->X += 3;
			Rectangle ^box = gcnew Rectangle(tl->X, tl->Y, 8, 8);
			itemBox->ExpandBox = box;
			Point ^center = gcnew Point(tl->X + 4, safe_cast<int>(topLeft->Y) + ItemHeight / 2);
			g->FillRectangle(Brushes::White, box);
			g->DrawRectangle(Pens::Gray, box);
			if (item->IsExpanded)
			{
				g->DrawRectangle(Pens::Gray, box);
			}
			else if (item->LegendItems != nullptr && item->LegendItems->Count() > 0)
			{
				g->DrawLine(Pens::Black, center->X, center->Y - 2, center->X, center->Y + 2);
			}
			g->DrawLine(Pens::Black, center->X - 2, center->Y, center->X + 2, center->Y);
			topLeft->X += 13;

		}

		void Legend::DrawCheckBoxes(Graphics ^g, PointF ^%topLeft, LegendBox ^itemBox)
		{
			ILegendItem ^item = itemBox->Item;
			if (item == nullptr)
			{
				return;
			}
			if (item->LegendSymbolMode != SymbolModes::Checkbox)
			{
				return;
			}


			if (item->Checked)
			{
				int top = safe_cast<int>(topLeft->Y) + (ItemHeight - _icoChecked->Height) / 2;
				int left = safe_cast<int>(topLeft->X) + 6;
				g->DrawIcon(_icoChecked, left, top);
				Rectangle ^box = gcnew Rectangle(left, top, _icoChecked->Width, _icoChecked->Height);
				itemBox->CheckBox = box;
			}
			else
			{
				int top = safe_cast<int>(topLeft->Y) + (ItemHeight - _icoUnchecked->Height) / 2;
				int left = safe_cast<int>(topLeft->X) + 6;
				g->DrawIcon(_icoUnchecked, left, top);
				Rectangle ^box = gcnew Rectangle(left, top, _icoChecked->Width, _icoChecked->Height);
				itemBox->CheckBox = box;
			}
			topLeft->X += 22;
		}

		void Legend::SizePage()
		{
			int w = Width;
			int totalHeight = 0;
			Graphics ^g = CreateGraphics();
			for each (ILegendItem ^li in _rootNodes)
			{
				Size ^itemSize = SizeItem(0, li, g);
				totalHeight += itemSize->Height;
				if (itemSize->Width > w)
				{
					w = itemSize->Width;
				}
			}
			int h = totalHeight;
			delete g;
			DocumentRectangle = gcnew Rectangle(0, 0, w, h);


		}

		Size ^Legend::SizeItem(int offset, ILegendItem ^item, Graphics ^g)
		{
			if (item == nullptr)
			{
				return gcnew Size(0, 0);
			}
			int width = offset + 30 + safe_cast<int>(g->MeasureString(item->LegendText, Font)->Width);
			int height = ItemHeight;
			if (item->LegendSymbolMode == SymbolModes::Symbol)
			{
				Size ^s = item->GetLegendSymbolSize();
				if (s->Height > ItemHeight)
				{
					height = s->Height;
				}
			}

			if (item->IsExpanded)
			{
				if (item->LegendItems != nullptr)
				{
					for each (ILegendItem ^child in item->LegendItems)
					{
						Size ^cs = SizeItem(offset + _indentation, child, g);
						height += cs->Height;
						if (cs->Width > width)
						{
							width = cs->Width;
						}
					}
				}
			}
			return gcnew Size(width, height);
		}

		void Legend::mapFrame_ItemChanged(Object ^sender, EventArgs ^e)
		{
			SizePage();
			ResetScroll();

			RefreshNodes();

		}

		LegendBox ^Legend::BottomBox::get()
		{
			return _legendBoxes[_legendBoxes->Count - 1];
		}

		LegendBox ^Legend::BoxFromItem(ILegendItem ^item)
		{
			for each (LegendBox ^box in _legendBoxes)
			{
				if (box->Item == item)
				{
					return box;
				}
			}
			return nullptr;
		}

		void Legend::RemoveItem(ILegendItem ^item, ILegendItem ^parent)
		{
			IGroup ^grp = dynamic_cast<IGroup^>(parent);
			if (grp != nullptr)
			{
				ILayer ^lyr = dynamic_cast<ILayer^>(item);
				if (lyr != nullptr)
				{
					grp->Layers->Remove(lyr);
				}
			}
		}
	}
}
