#include "LayoutLegend.h"

using namespace System;
using namespace System::Collections::Generic;
//using namespace System::Linq;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Design;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			LayoutMap ^LayoutLegend::Map::get()
			{
				return _layoutMap;
			}

			void LayoutLegend::Map::set(LayoutMap ^value)
			{
				if (value != nullptr && value != _layoutMap)
				{
					_layoutMap = value;
					_layers->Clear();
					if (Map->MapControl != nullptr)
					{
						for (int i = 0; i < Map->MapControl->Layers->Count; i++)
						{
							_layers->Add(Map->MapControl->Layers[i]);
						}
					}

					LayoutElement::UpdateThumbnail();
					LayoutElement::OnInvalidate();
				}
				else if (value == nullptr)
				{
					_layers->Clear();
				}
			}

			List<int> ^LayoutLegend::Layers::get()
			{
				if (Map->MapControl == nullptr)
				{
					return gcnew List<int>();
				}
				List<int> ^layerInts = gcnew List<int>();
				for (int i = 0; i < Map->MapControl->Layers->Count; i++)
				{
					if (_layers->Contains(Map->MapControl->Layers[i]))
					{
						layerInts->Add(i);
					}
				}
				return layerInts;
			}

			void LayoutLegend::Layers::set(List<int> ^value)
			{
				if (Map->MapControl != nullptr)
				{
					_layers->Clear();
					value->Sort();
					value->Reverse();
					for each (int i in value)
					{
						if (i < Map->MapControl->Layers->Count)
						{
							_layers->Add(Map->MapControl->Layers[i]);
						}
					}
				}
				else
				{
					_layers->Clear();
				}
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			Font ^LayoutLegend::Font::get()
			{
				return _font;
			}

			void LayoutLegend::Font::set(System::Drawing::Font ^value)
			{
				_font = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			Color LayoutLegend::Color::get()
			{
				return _color;
			}

			void LayoutLegend::Color::set(System::Drawing::Color value)
			{
				_color = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			int LayoutLegend::NumColumns::get()
			{
				return _numCol;
			}

			void LayoutLegend::NumColumns::set(int value)
			{
				if (value < 1)
				{
					_numCol = 1;
				}
				else
				{
					_numCol = value;
				}
				UpdateThumbnail();
				OnInvalidate();
			}

			TextRenderingHint ^LayoutLegend::TextHint::get()
			{
				return _textHint;
			}

			void LayoutLegend::TextHint::set(TextRenderingHint ^value)
			{
				_textHint = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			TopoGraphicxGIS::Layout::LayoutControl ^LayoutLegend::LayoutControl::get()
			{
				return _layoutControl;
			}

			void LayoutLegend::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
			{
				_layoutControl = value;
				_layoutControl->ElementsChanged += gcnew System::EventHandler(this, &LayoutLegend::LayoutControlElementsChanged);
			}

			void LayoutLegend::LayoutControlElementsChanged(Object ^sender, EventArgs ^e)
			{
				if (_layoutControl->LayoutElements->Contains(_layoutMap) == false)
				{
					Map = nullptr;
				}
			}

			LayoutLegend::LayoutLegend()
			{
				Name = "Legend";
				_font = gcnew System::Drawing::Font("Arial", 10);
				_color = System::Drawing::Color::Black;
				_textHint = TextRenderingHint::AntiAliasGridFit;
				_numCol = 1;
				_layers = gcnew List<IMapLayer^>();
				ResizeStyle = Layout::ResizeStyle::NoScaling;
			}

			void LayoutLegend::Draw(Graphics ^g, bool printing)
			{
				//Make sure we don't get any null reference exceptions
				if (_layoutMap == nullptr || _layoutMap->MapControl == nullptr || _layoutMap->MapControl->Legend == nullptr)
				{
					return;
				}

				//Makes sure that it is big enough to be drawn to
				if (Size->Width < 1 || Size->Height < 1)
				{
					return;
				}

				//Saves the old graphis settings
				TextRenderingHint ^oldTextHint = g->TextRenderingHint;
				g->TextRenderingHint = _textHint;
				Matrix ^oldTrans = g->Transform;

				//Calculates the size of each item and the max number of columns and rows
				SizeF ^itemSize = gcnew SizeF(Size->Width / NumColumns, g->MeasureString("SampleText", _font)->Height + 4);
				int maxCol = Convert::ToInt32(Size->Width / itemSize->Width);
				int maxRow = Convert::ToInt32(Math::Floor(Size->Height / itemSize->Height));
				int col = 0;
				int row = 0;

				//Loops through all of the legend items and populates the legend
				for each (IMapLayer ^mapLayer in _layers)
				{
					if (mapLayer->LegendItems == nullptr)
					{
						DrawLegendItem(g, mapLayer, itemSize, col, row, maxCol, maxRow);
					}
					else
					{
						DrawLegendList(g, mapLayer->LegendItems, itemSize, col, row, maxCol, maxRow);
					}
				}

				//Restored the old graphics settings
				g->Transform = oldTrans;
				g->TextRenderingHint = oldTextHint;
			}

			void LayoutLegend::DrawLegendList(Graphics ^g, IEnumerable<ILegendItem^> ^items, SizeF ^itemSize, int %col, int %row, int %maxCol, int %maxRow)
			{
				//If we are passed the max size return;
				if (col > maxCol)
				{
					return;
				}

				if (items == nullptr || items->Count() == 0)
				{
					return;
				}
				List<ILegendItem^> ^itemList = items->ToList();



				for (int i = itemList->Count - 1; i >= 0; i--)
				{
					if (itemList[i]->LegendItems == nullptr)
					{
						DrawLegendItem(g, itemList[i], itemSize, col, row, maxCol, maxRow);
					}
					else
					{
						DrawLegendList(g, itemList[i]->LegendItems, itemSize, col, row, maxCol, maxRow);
					}
				}

			}

			void LayoutLegend::DrawLegendItem(Graphics ^g, ILegendItem ^item, SizeF ^itemSize, int %col, int %row, int %maxCol, int %maxRow)
			{
				if (row >= maxRow)
				{
					row = 0;
					col++;
					if (col > maxCol)
					{
						return;
					}
				}

				g->TranslateTransform(LocationF->X + (col * itemSize->Width), LocationF->Y + (row * itemSize->Height));
				item->PrintLegendItem(g, _font, _color, itemSize);
				g->TranslateTransform(-(LocationF->X + (col * itemSize->Width)), -(LocationF->Y + (row * itemSize->Height)));
				row++;
			}
		}
	}
}
