#include "LayoutControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Printing;
using namespace System::Windows::Forms;
using namespace System::Diagnostics;
using namespace System::Xml;
using namespace TopoGraphicxGIS::Layout::Elements;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Layout
	{

		List<LayoutElement^> ^LayoutControl::SelectedLayoutElements::get()
		{
			return _selectedLayoutElements;
		}

		List<LayoutElement^> ^LayoutControl::LayoutElements::get()
		{
			return _layoutElements;
		}

		String ^LayoutControl::Filename::get()
		{
			return _filename;
		}

		void LayoutControl::Filename::set(String ^value)
		{
			_filename = value;
			OnFilenameChanged(nullptr);
		}

		PrinterSettings ^LayoutControl::PrinterSettings::get()
		{
			return _printerSettings;
		}

		void LayoutControl::PrinterSettings::set(System::Drawing::Printing::PrinterSettings ^value)
		{
			_printerSettings = value;
			Invalidate();
		}

		TopoGraphicxGIS::Layout::LayoutMenuStrip ^LayoutControl::LayoutMenuStrip::get()
		{
			return _layoutMenuStrip;
		}

		void LayoutControl::LayoutMenuStrip::set(TopoGraphicxGIS::Layout::LayoutMenuStrip ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutMenuStrip = value;
			_layoutMenuStrip->LayoutControl = this;
		}

		LayoutPropertyGrid ^LayoutControl::LayoutPropertyGrip::get()
		{
			return _layoutPropertyGrip;
		}

		void LayoutControl::LayoutPropertyGrip::set(LayoutPropertyGrid ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutPropertyGrip = value;
			_layoutPropertyGrip->LayoutControl = this;
		}

		Map::MapControl ^LayoutControl::MapControl::get()
		{
			return _mapControl;
		}

		void LayoutControl::MapControl::set(Map::MapControl ^value)
		{
			_mapControl = value;
		}

		TopoGraphicxGIS::Layout::LayoutZoomToolStrip ^LayoutControl::LayoutZoomToolStrip::get()
		{
			return _layoutZoomToolStrip;
		}

		void LayoutControl::LayoutZoomToolStrip::set(TopoGraphicxGIS::Layout::LayoutZoomToolStrip ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutZoomToolStrip = value;
			_layoutZoomToolStrip->LayoutControl = this;
		}

		TopoGraphicxGIS::Layout::LayoutListBox ^LayoutControl::LayoutListBox::get()
		{
			return _layoutListBox;
		}

		void LayoutControl::LayoutListBox::set(TopoGraphicxGIS::Layout::LayoutListBox ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutListBox = value;
			_layoutListBox->LayoutControl = this;
		}

		TopoGraphicxGIS::Layout::LayoutDocToolStrip ^LayoutControl::LayoutDocToolStrip::get()
		{
			return _layoutDocToolStrip;
		}

		void LayoutControl::LayoutDocToolStrip::set(TopoGraphicxGIS::Layout::LayoutDocToolStrip ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutDocToolStrip = value;
			_layoutDocToolStrip->LayoutControl = this;
		}

		TopoGraphicxGIS::Layout::LayoutInsertToolStrip ^LayoutControl::LayoutInsertToolStrip::get()
		{
			return _layoutInsertToolStrip;
		}

		void LayoutControl::LayoutInsertToolStrip::set(TopoGraphicxGIS::Layout::LayoutInsertToolStrip ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutInsertToolStrip = value;
			_layoutInsertToolStrip->LayoutControl = this;
		}

		TopoGraphicxGIS::Layout::LayoutMapToolStrip ^LayoutControl::LayoutMapToolStrip::get()
		{
			return _layoutMapToolStrip;
		}

		void LayoutControl::LayoutMapToolStrip::set(TopoGraphicxGIS::Layout::LayoutMapToolStrip ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutMapToolStrip = value;
			_layoutMapToolStrip->LayoutControl = this;
		}

		bool LayoutControl::ShowMargin::get()
		{
			return _showMargin;
		}

		void LayoutControl::ShowMargin::set(bool value)
		{
			_showMargin = value;
			Invalidate();
		}

		float LayoutControl::Zoom::get()
		{
			return _zoom;
		}

		void LayoutControl::Zoom::set(float value)
		{
			PointF ^paperCenter = ScreenToPaper((Width - _vScrollBar->Width - 4) / 2.0F, (Height - _hScrollBar->Height - 4) / 2.0F);
			if (value <= 0.1F)
			{
				_zoom = 0.1F;
			}
			else
			{
				_zoom = value;
			}
			CenterPaperOnPoint(paperCenter);
			OnZoomChanged(nullptr);
		}

		SmoothingMode LayoutControl::DrawingQuality::get()
		{
			return _drawingQuality;
		}

		void LayoutControl::DrawingQuality::set(SmoothingMode value)
		{
			_drawingQuality = value;
		}

		Boolean LayoutControl::MapPanMode::get()
		{
			if (_mouseMode == MouseMode::PanMap || _mouseMode == MouseMode::StartPanMap)
			{
				return true;
			}
			return false;
		}

		void LayoutControl::MapPanMode::set(Boolean value)
		{
			if (value)
			{
				_mouseMode = MouseMode::StartPanMap;
			}
			else
			{
				_mouseMode = MouseMode::Default;
			}
		}

		int LayoutControl::PaperWidth::get()
		{
			if (_printerSettings->DefaultPageSettings->Landscape)
			{
				return _printerSettings->DefaultPageSettings->PaperSize->Height;
			}
			return _printerSettings->DefaultPageSettings->PaperSize->Width;
		}

		int LayoutControl::PaperHeight::get()
		{
			if (_printerSettings->DefaultPageSettings->Landscape)
			{
				return _printerSettings->DefaultPageSettings->PaperSize->Width;
			}
			return _printerSettings->DefaultPageSettings->PaperSize->Height;
		}

		void LayoutControl::RemoveFromLayout(LayoutElement ^le)
		{
			_selectedLayoutElements->Remove(le);
			OnSelectionChanged(nullptr);
			_layoutElements->Remove(le);
			OnElementsChanged(nullptr);
			Invalidate(gcnew System::Drawing::Region(PaperToScreen(le->Rectangle)));
		}

		void LayoutControl::ClearLayout()
		{
			_selectedLayoutElements->Clear();
			OnSelectionChanged(nullptr);
			_layoutElements->Clear();
			OnElementsChanged(nullptr);
			Invalidate();
		}

		void LayoutControl::AddToSelection(LayoutElement ^le)
		{
			_selectedLayoutElements->Add(le);
			Invalidate(gcnew System::Drawing::Region(PaperToScreen(le->Rectangle)));
			OnSelectionChanged(nullptr);
		}

		void LayoutControl::AddToSelection(List<LayoutElement^> ^le)
		{
			_selectedLayoutElements->AddRange(le);
			Invalidate();
			OnSelectionChanged(nullptr);
		}

		void LayoutControl::RemoveFromSelection(LayoutElement ^le)
		{
			_selectedLayoutElements->Remove(le);
			Invalidate(gcnew System::Drawing::Region(PaperToScreen(le->Rectangle)));
			OnSelectionChanged(nullptr);
		}

		void LayoutControl::ClearSelection()
		{
			_selectedLayoutElements->Clear();
			Invalidate();
			OnSelectionChanged(nullptr);
		}

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		LayoutControl::~LayoutControl()
		{
			if (components)
			{
				delete components;
			}
		}

		LayoutControl::LayoutControl()
		{
			InitializeComponent();
			_printerSettings = gcnew System::Drawing::Printing::PrinterSettings();
			_filename = "";

			//This code is used to speed up drawing because for some reason accessing .PaperSize is slow with its default value
			//I know its ugly but it speeds things up from 80ms to 0ms
			PageSetupForm ^tempForm = gcnew PageSetupForm(_printerSettings);
			tempForm->OK_Button_Click(nullptr, nullptr);

			_drawingQuality = SmoothingMode::HighQuality;
			_zoom = 1;
			ZoomFitToScreen();
		}

		void LayoutControl::NewLayout(bool promptSave)
		{
			if (_layoutElements->Count > 0 && promptSave)
			{
				DialogResult dr = MessageBox::Show(this, MessageStrings::LayoutSaveFirst, "TopoGraphicxGIS Print Layout", MessageBoxButtons::YesNoCancel);
				if (dr == DialogResult::Cancel)
				{
					return;
				}
				if (dr == DialogResult::Yes)
				{
					SaveLayout(true);
				}
			}

			ClearLayout();
			Filename = "";
		}

		void LayoutControl::LoadLayout(bool promptSave)
		{
			if (_layoutElements->Count > 0 && promptSave)
			{
				DialogResult dr = MessageBox::Show(this, MessageStrings::LayoutSaveFirst, "TopoGraphicxGIS Print Layout", MessageBoxButtons::YesNoCancel);
				if (dr == DialogResult::Cancel)
				{
					return;
				}
				if (dr == DialogResult::OK)
				{
					SaveLayout(true);
				}
			}
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Title = MessageStrings::LayoutLoadDialogTitle;
			ofd->CheckFileExists = true;
			ofd->Filter = "TopoGraphicxGIS Layout File (*.mwl)|*.mwl";
			ofd->Multiselect = false;
			if (ofd->ShowDialog(this) == DialogResult::OK)
			{
				try
				{
					LoadLayout(ofd->FileName);
				}
				catch (Exception ^e)
				{
					MessageBox::Show(MessageStrings::LayoutErrorLoad + e->Message, "TopoGraphicxGIS Print Layout", MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
		}

		void LayoutControl::LoadLayout(String ^filename)
		{
			//Open the model xml document
			XmlDocument ^layoutXmlDoc = gcnew XmlDocument();
			layoutXmlDoc->Load(filename);
			XmlElement ^root = layoutXmlDoc->DocumentElement;

			List<LayoutElement^> ^loadList = gcnew List<LayoutElement^>();

			if (root != nullptr)
			{
				if (root->Name == "TopoGraphicxGISLayout")
				{
					//This creates instances of all the elements 
					XmlNode ^child = root->LastChild;
					while (child != nullptr)
					{
						LayoutElement ^newLe = nullptr;
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//						switch (child.ChildNodes[0].Name)
//ORIGINAL LINE: case "Bitmap":
						if (child->ChildNodes[0]->Name == "Bitmap")
						{
								newLe = gcnew LayoutBitmap();
						}
//ORIGINAL LINE: case "Legend":
						else if (child->ChildNodes[0]->Name == "Legend")
						{
								newLe = CreateLegendElement();
						}
//ORIGINAL LINE: case "Map":
						else if (child->ChildNodes[0]->Name == "Map")
						{
								newLe = CreateMapElement();
						}
//ORIGINAL LINE: case "NorthArrow":
						else if (child->ChildNodes[0]->Name == "NorthArrow")
						{
								newLe = gcnew LayoutNorthArrow();
						}
//ORIGINAL LINE: case "Rectangle":
						else if (child->ChildNodes[0]->Name == "Rectangle")
						{
								newLe = gcnew LayoutRectangle();
						}
//ORIGINAL LINE: case "ScaleBar":
						else if (child->ChildNodes[0]->Name == "ScaleBar")
						{
								newLe = CreateScaleBarElement();
						}
//ORIGINAL LINE: case "Text":
						else if (child->ChildNodes[0]->Name == "Text")
						{
								newLe = gcnew LayoutText();
						}
						if (newLe != nullptr)
						{
							newLe->Name = child->Attributes["Name"]->Value;
							newLe->Invalidated += gcnew System::EventHandler(this, &LayoutControl::LeInvalidated);
							newLe->Rectangle = RectangleF(float::Parse(child->Attributes["RectangleX"]->Value, System::Globalization::CultureInfo::InvariantCulture), float::Parse(child->Attributes["RectangleY"]->Value, System::Globalization::CultureInfo::InvariantCulture), float::Parse(child->Attributes["RectangleWidth"]->Value, System::Globalization::CultureInfo::InvariantCulture), float::Parse(child->Attributes["RectangleHeight"]->Value, System::Globalization::CultureInfo::InvariantCulture));
							newLe->ResizeStyle = safe_cast<ResizeStyle>(Enum::Parse(ResizeStyle::typeid, child->Attributes["ResizeStyle"]->Value));
							loadList->Insert(0,newLe);
						}
						child = child->PreviousSibling;
					}

					//Since some of the elements may be dependant on elements already being added we add their other properties after we add them all                
					child = root->LastChild;
					for (int i = loadList->Count - 1; i >= 0; i--)
					{
						if (child != nullptr)
						{
							XmlNode ^innerChild = child->ChildNodes[0];
							if (dynamic_cast<LayoutBitmap^>(loadList[i]) != nullptr)
							{
								LayoutBitmap ^lb = dynamic_cast<LayoutBitmap^>(loadList[i]);
								if (lb != nullptr)
								{
									lb->Filename = innerChild->Attributes["Filename"]->Value;
									lb->PreserveAspectRatio = Convert::ToBoolean(innerChild->Attributes["PreserveAspectRatio"]->Value);
									lb->Draft = Convert::ToBoolean(innerChild->Attributes["Draft"]->Value);
								}
							}
							else if (dynamic_cast<LayoutLegend^>(loadList[i]) != nullptr)
							{
								LayoutLegend ^ll = dynamic_cast<LayoutLegend^>(loadList[i]);
								if (ll != nullptr)
								{
									ll->LayoutControl = this;
									ll->TextHint = safe_cast<System::Drawing::Text::TextRenderingHint^>(Enum::Parse(System::Drawing::Text::TextRenderingHint::typeid, innerChild->Attributes["TextHint"]->Value));
									ll->Color = safe_cast<Color>(TypeDescriptor::GetConverter(Color::typeid)->ConvertFromInvariantString(innerChild->Attributes["Color"]->Value));
									ll->Font = safe_cast<System::Drawing::Font>(TypeDescriptor::GetConverter(Font::typeid)->ConvertFromString(innerChild->Attributes["Font"]->Value));
								}
								int mapIndex = Convert::ToInt32(innerChild->Attributes["Map"]->Value);
								if (mapIndex >= 0)
								{
									if (ll != nullptr)
									{
										ll->Map = dynamic_cast<LayoutMap^>(loadList[mapIndex]);
									}
								}
								String ^layStr = innerChild->Attributes["Layers"]->Value;
								List<int> ^layers = gcnew List<int>();
								while (layStr->EndsWith("|"))
								{
									layStr = layStr->TrimEnd((gcnew String("|"))->ToCharArray());
									layers->Add(safe_cast<int>(TypeDescriptor::GetConverter(int::typeid)->ConvertFromString(layStr->Substring(layStr->LastIndexOf("|") + 1))));
									layStr = layStr->Substring(0, layStr->LastIndexOf("|") + 1);
								}
								if (ll != nullptr)
								{
									ll->NumColumns = safe_cast<int>(TypeDescriptor::GetConverter(int::typeid)->ConvertFromString(innerChild->Attributes["NumColumns"]->Value));
									ll->Layers = layers;
								}
							}
							else if (dynamic_cast<LayoutMap^>(loadList[i]) != nullptr)
							{
								LayoutMap ^lm = dynamic_cast<LayoutMap^>(loadList[i]);
								Geometries::Envelope ^env = gcnew Geometries::Envelope();
								env->Minimum->X = safe_cast<double>(TypeDescriptor::GetConverter(double::typeid)->ConvertFromInvariantString(innerChild->Attributes["EnvelopeXmin"]->Value));
								env->Minimum->Y = safe_cast<double>(TypeDescriptor::GetConverter(double::typeid)->ConvertFromInvariantString(innerChild->Attributes["EnvelopeYmin"]->Value));
								env->Maximum->X = safe_cast<double>(TypeDescriptor::GetConverter(double::typeid)->ConvertFromInvariantString(innerChild->Attributes["EnvelopeXmax"]->Value));
								env->Maximum->Y = safe_cast<double>(TypeDescriptor::GetConverter(double::typeid)->ConvertFromInvariantString(innerChild->Attributes["EnvelopeYmax"]->Value));
								if (lm != nullptr)
								{
									lm->Envelope = env;
								}
							}
							else if (dynamic_cast<LayoutNorthArrow^>(loadList[i]) != nullptr)
							{
								LayoutNorthArrow ^na = dynamic_cast<LayoutNorthArrow^>(loadList[i]);
								if (na != nullptr)
								{
									na->Color = safe_cast<Color^>(TypeDescriptor::GetConverter(Color::typeid)->ConvertFromInvariantString(innerChild->Attributes["Color"]->Value));
									na->NorthArrowStyle = safe_cast<NorthArrowStyle>(Enum::Parse(NorthArrowStyle::typeid, innerChild->Attributes["Style"]->Value));
									if (innerChild->Attributes["Rotation"] != nullptr)
									{
										na->Rotation = safe_cast<float>(TypeDescriptor::GetConverter(float::typeid)->ConvertFromInvariantString(innerChild->Attributes["Rotation"]->Value));
									}
								}
							}
							else if (dynamic_cast<LayoutRectangle^>(loadList[i]) != nullptr)
							{
								LayoutRectangle ^lr = dynamic_cast<LayoutRectangle^>(loadList[i]);
								if (lr != nullptr)
								{
									lr->Color = safe_cast<Color>(TypeDescriptor::GetConverter(Color::typeid)->ConvertFromString(innerChild->Attributes["Color"]->Value));
									lr->BackColor = safe_cast<Color>(TypeDescriptor::GetConverter(Color::typeid)->ConvertFromString(innerChild->Attributes["BackColor"]->Value));
									lr->OutlineWidth = Convert::ToInt32(innerChild->Attributes["OutlineWidth"]->Value);
								}
							}
							else if (dynamic_cast<LayoutScaleBar^>(loadList[i]) != nullptr)
							{
								LayoutScaleBar ^lsc = dynamic_cast<LayoutScaleBar^>(loadList[i]);
								if (lsc != nullptr)
								{
									lsc->LayoutControl = this;
									lsc->TextHint = safe_cast<System::Drawing::Text::TextRenderingHint^>(Enum::Parse(System::Drawing::Text::TextRenderingHint::typeid, innerChild->Attributes["TextHint"]->Value));
									lsc->Color = safe_cast<Color>(TypeDescriptor::GetConverter(Color::typeid)->ConvertFromString(innerChild->Attributes["Color"]->Value));
									lsc->Font = safe_cast<System::Drawing::Font^>(TypeDescriptor::GetConverter(Font::typeid)->ConvertFromString(innerChild->Attributes["Font"]->Value));
									lsc->BreakBeforeZero = Convert::ToBoolean(innerChild->Attributes["BreakBeforeZero"]->Value);
									lsc->NumberOfBreaks = Convert::ToInt32(innerChild->Attributes["NumberOfBreaks"]->Value);
									lsc->Unit = safe_cast<ScaleBarUnits>(Enum::Parse(ScaleBarUnits::typeid, innerChild->Attributes["Unit"]->Value));
									lsc->UnitText = innerChild->Attributes["UnitText"]->Value;
								}
								int mapIndex = Convert::ToInt32(innerChild->Attributes["Map"]->Value);
								if (mapIndex >= 0)
								{
									if (lsc != nullptr)
									{
										lsc->Map = dynamic_cast<LayoutMap^>(loadList[mapIndex]);
									}
								}
							}
							else if (dynamic_cast<LayoutText^>(loadList[i]) != nullptr)
							{
								LayoutText ^lt = dynamic_cast<LayoutText^>(loadList[i]);
								if (lt != nullptr)
								{
									lt->TextHint = safe_cast<System::Drawing::Text::TextRenderingHint^>(Enum::Parse(System::Drawing::Text::TextRenderingHint::typeid, innerChild->Attributes["TextHint"]->Value));
									lt->Color = safe_cast<Color>(TypeDescriptor::GetConverter(Color::typeid)->ConvertFromString(innerChild->Attributes["Color"]->Value));
									lt->Font = safe_cast<System::Drawing::Font^>(TypeDescriptor::GetConverter(Font::typeid)->ConvertFromString(innerChild->Attributes["Font"]->Value));
									lt->ContentAlignment = safe_cast<ContentAlignment>(TypeDescriptor::GetConverter(ContentAlignment::typeid)->ConvertFromString(innerChild->Attributes["ContentAlignment"]->Value));
									lt->Text = innerChild->Attributes["Text"]->Value;
								}
							}
						}
						if (child != nullptr)
						{
							child = child->PreviousSibling;
						}
					}
					_layoutElements->Clear();
					_selectedLayoutElements->Clear();
					_layoutElements->InsertRange(0, loadList);
					Filename = filename;
					Invalidate();
					OnElementsChanged(nullptr);
				}
			}
		}

		void LayoutControl::CloseLayout()
		{
			if (_layoutElements->Count > 0)
			{
				DialogResult dr = MessageBox::Show(this, MessageStrings::LayoutSaveFirst, "TopoGraphicxGIS Print Layout", MessageBoxButtons::YesNo);
				if (dr == DialogResult::Yes)
				{
					SaveLayout(true);
				}
			}
		}

		void LayoutControl::SaveLayout(bool promptSaveAs)
		{
			String ^tempFilename = Filename;
			if (Filename == "" || promptSaveAs)
			{
				SaveFileDialog ^sfd = gcnew SaveFileDialog();
				sfd->Title = MessageStrings::LayoutSaveDialogTitle;
				sfd->Filter = "TopoGraphicxGIS Layout File (*.mwl)|*.mwl";
				sfd->AddExtension = true;
				sfd->OverwritePrompt = true;
				if (sfd->ShowDialog(this) == DialogResult::OK)
				{
					tempFilename = sfd->FileName;
				}
				else
				{
					return;
				}
			}
			try
			{
				SaveLayout(tempFilename);
				Filename = tempFilename;
			}
			catch (Exception ^e)
			{
				MessageBox::Show(MessageStrings::LayoutErrorSave + e->Message, "TopoGraphicxGIS Print Layout", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void LayoutControl::SaveLayout(String ^filename)
		{
			//Creates the model xml document
			XmlDocument ^layoutXmlDoc = gcnew XmlDocument();

			XmlElement ^root = layoutXmlDoc->CreateElement("TopoGraphicxGISLayout");
			layoutXmlDoc->AppendChild(root);

			//Saves the Tools and their output configuration to the model
			for each (LayoutElement ^le in _layoutElements)
			{
				XmlElement ^element = layoutXmlDoc->CreateElement("Element");
				element->SetAttribute("Name", le->Name);
				if (dynamic_cast<LayoutBitmap^>(le) != nullptr)
				{
					LayoutBitmap ^lb = dynamic_cast<LayoutBitmap^>(le);
					XmlElement ^bitmap = layoutXmlDoc->CreateElement("Bitmap");
					bitmap->SetAttribute("Filename", lb->Filename);
					bitmap->SetAttribute("PreserveAspectRatio", lb->PreserveAspectRatio.ToString());
					bitmap->SetAttribute("Draft", lb->Draft.ToString());
					element->AppendChild(bitmap);
				}
				else if (dynamic_cast<LayoutLegend^>(le) != nullptr)
				{
					LayoutLegend ^ll = dynamic_cast<LayoutLegend^>(le);
					XmlElement ^legend = layoutXmlDoc->CreateElement("Legend");
					legend->SetAttribute("TextHint", ll->TextHint->ToString());
					legend->SetAttribute("Color", TypeDescriptor::GetConverter(Color::typeid)->ConvertToInvariantString(ll->Color));
					legend->SetAttribute("Font", TypeDescriptor::GetConverter(Font::typeid)->ConvertToInvariantString(ll->Font));
					legend->SetAttribute("Map", _layoutElements->IndexOf(ll->Map).ToString());
					String ^layerString = "";
					for each (int i in ll->Layers)
					{
						layerString = layerString + TypeDescriptor::GetConverter(int::typeid)->ConvertToInvariantString(i) + "|";
					}
					legend->SetAttribute("Layers", layerString);
					legend->SetAttribute("NumColumns", TypeDescriptor::GetConverter(int::typeid)->ConvertToInvariantString(ll->NumColumns));
					element->AppendChild(legend);
				}
				else if (dynamic_cast<LayoutMap^>(le) != nullptr)
				{
					LayoutMap ^lm = dynamic_cast<LayoutMap^>(le);
					XmlElement ^map = layoutXmlDoc->CreateElement("Map");
					map->SetAttribute("EnvelopeXmin", TypeDescriptor::GetConverter(double::typeid)->ConvertToInvariantString(lm->Envelope->Minimum->X));
					map->SetAttribute("EnvelopeYmin", TypeDescriptor::GetConverter(double::typeid)->ConvertToInvariantString(lm->Envelope->Minimum->Y));
					map->SetAttribute("EnvelopeXmax", TypeDescriptor::GetConverter(double::typeid)->ConvertToInvariantString(lm->Envelope->Maximum->X));
					map->SetAttribute("EnvelopeYmax", TypeDescriptor::GetConverter(double::typeid)->ConvertToInvariantString(lm->Envelope->Maximum->Y));
					element->AppendChild(map);
				}
				else if (dynamic_cast<LayoutNorthArrow^>(le) != nullptr)
				{
					LayoutNorthArrow ^na = dynamic_cast<LayoutNorthArrow^>(le);
					XmlElement ^northArrow = layoutXmlDoc->CreateElement("NorthArrow");
					northArrow->SetAttribute("Color", TypeDescriptor::GetConverter(Color::typeid)->ConvertToInvariantString(na->Color));
					northArrow->SetAttribute("Style", na->NorthArrowStyle.ToString());
					northArrow->SetAttribute("Rotation", TypeDescriptor::GetConverter(float::typeid)->ConvertToInvariantString(na->Rotation));
					element->AppendChild(northArrow);
				}
				else if (dynamic_cast<LayoutRectangle^>(le) != nullptr)
				{
					LayoutRectangle ^lr = dynamic_cast<LayoutRectangle^>(le);
					XmlElement ^rectangle = layoutXmlDoc->CreateElement("Rectangle");
					rectangle->SetAttribute("Color", TypeDescriptor::GetConverter(Color::typeid)->ConvertToInvariantString(lr->Color));
					rectangle->SetAttribute("BackColor", TypeDescriptor::GetConverter(Color::typeid)->ConvertToInvariantString(lr->BackColor));
					rectangle->SetAttribute("OutlineWidth", lr->OutlineWidth.ToString());
					element->AppendChild(rectangle);
				}
				else if (dynamic_cast<LayoutScaleBar^>(le) != nullptr)
				{
					LayoutScaleBar ^lsc = dynamic_cast<LayoutScaleBar^>(le);
					XmlElement ^scaleBar = layoutXmlDoc->CreateElement("ScaleBar");
					scaleBar->SetAttribute("TextHint", lsc->TextHint->ToString());
					scaleBar->SetAttribute("Color", TypeDescriptor::GetConverter(Color::typeid)->ConvertToInvariantString(lsc->Color));
					scaleBar->SetAttribute("Font", TypeDescriptor::GetConverter(Font::typeid)->ConvertToInvariantString(lsc->Font));
					scaleBar->SetAttribute("BreakBeforeZero", lsc->BreakBeforeZero.ToString());
					scaleBar->SetAttribute("NumberOfBreaks", lsc->NumberOfBreaks.ToString());
					scaleBar->SetAttribute("Unit", lsc->Unit.ToString());
					scaleBar->SetAttribute("UnitText", lsc->UnitText);
					scaleBar->SetAttribute("Map", _layoutElements->IndexOf(lsc->Map).ToString());
					element->AppendChild(scaleBar);
				}
				else if (dynamic_cast<LayoutText^>(le) != nullptr)
				{
					LayoutText ^lt = dynamic_cast<LayoutText^>(le);
					XmlElement ^layoutText = layoutXmlDoc->CreateElement("Text");
					layoutText->SetAttribute("TextHint", lt->TextHint->ToString());
					layoutText->SetAttribute("Color", TypeDescriptor::GetConverter(Color::typeid)->ConvertToInvariantString(lt->Color));
					layoutText->SetAttribute("Font", TypeDescriptor::GetConverter(Font::typeid)->ConvertToInvariantString(lt->Font));
					layoutText->SetAttribute("ContentAlignment", lt->ContentAlignment->ToString());
					layoutText->SetAttribute("Text", lt->Text);
					element->AppendChild(layoutText);
				}

				element->SetAttribute("RectangleX", TypeDescriptor::GetConverter(float::typeid)->ConvertToInvariantString(le->Rectangle->X));
				element->SetAttribute("RectangleY", TypeDescriptor::GetConverter(float::typeid)->ConvertToInvariantString(le->Rectangle->Y));
				element->SetAttribute("RectangleWidth", TypeDescriptor::GetConverter(float::typeid)->ConvertToInvariantString(le->Rectangle->Width));
				element->SetAttribute("RectangleHeight", TypeDescriptor::GetConverter(float::typeid)->ConvertToInvariantString(le->Rectangle->Height));
				element->SetAttribute("ResizeStyle", le->ResizeStyle.ToString());
				root->AppendChild(element);
			}

			layoutXmlDoc->Save(filename);
		}

		void LayoutControl::AddToLayout(LayoutElement ^le)
		{
			String ^leName = le->Name + " 1";
			int i = 2;
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
			while (_layoutElements->FindAll((LayoutElement ^o) =>(gcnew array<Object^> {return(o->Name == leName);}))->Count > 0)
			{
				leName = le->Name + " " + i;
				i++;
			}
			le->Name = leName;

			_layoutElements->Insert(0, le);
			OnElementsChanged(nullptr);
			le->Invalidated += gcnew System::EventHandler(this, &LayoutControl::LeInvalidated);
			Invalidate(gcnew System::Drawing::Region(PaperToScreen(le->Rectangle)));
		}

		void LayoutControl::ShowChoosePrinterDialog()
		{
			PrintDialog ^pd = gcnew PrintDialog();
			pd->PrinterSettings = _printerSettings;
			pd->ShowDialog();
			Invalidate();
		}

		void LayoutControl::ShowPageSetupDialog()
		{
			PageSetupForm ^setupFrom = gcnew PageSetupForm(_printerSettings);
			setupFrom->ShowDialog(this);
			Invalidate();
		}

		void LayoutControl::Print()
		{
			PrintDocument ^pd = gcnew PrintDocument();
			pd->PrinterSettings = _printerSettings;
			pd->PrintPage += this->PrintPage;
			pd->Print();
		}

		void LayoutControl::RefreshElements()
		{
			_suppressLEinvalidate = true;
			for each (LayoutElement ^le in _layoutElements)
			{
				le->RefreshElement();
			}
			_suppressLEinvalidate = false;
			Invalidate();
		}

		void LayoutControl::PrintPage(Object ^sender, PrintPageEventArgs ^e)
		{
			LayoutElement ^le;
			for (int i = LayoutElements->Count - 1; i >= 0; i--)
			{
				le = LayoutElements[i];
				e->Graphics->Clip = gcnew System::Drawing::Region(le->Rectangle);
				le->Draw(e->Graphics, true);
			}
		}

		void LayoutControl::ZoomIn()
		{
			Zoom = Zoom + 0.1F;
		}

		void LayoutControl::ZoomOut()
		{
			Zoom = Zoom - 0.1F;
		}

		void LayoutControl::ZoomFitToScreen()
		{
			float xZoom = (Width - 50) / (PaperWidth * 96.0F / 100.0F);
			float yZoom = (Height - 50) / (PaperHeight * 96.0F / 100.0F);
			if (xZoom < yZoom)
			{
				_zoom = xZoom;
			}
			else
			{
				_zoom = yZoom;
			}
			CenterPaperOnPoint(gcnew PointF(PaperWidth / 2.0F, PaperHeight / 2.0F));
			OnZoomChanged(nullptr);
		}

		void LayoutControl::ZoomInMap(LayoutMap ^lm)
		{
			double tenPerWidth = (lm->Envelope->Maximum->X - lm->Envelope->Minimum->X) / 20;
			double tenPerHeight = (lm->Envelope->Maximum->Y - lm->Envelope->Minimum->Y) / 20;
			Geometries::Envelope ^envl = gcnew Geometries::Envelope();
			envl->Minimum->X = lm->Envelope->Minimum->X + tenPerWidth;
			envl->Minimum->Y = lm->Envelope->Minimum->Y + tenPerHeight;
			envl->Maximum->X = lm->Envelope->Maximum->X - tenPerWidth;
			envl->Maximum->Y = lm->Envelope->Maximum->Y - tenPerWidth;
			lm->Envelope = envl;
		}

		void LayoutControl::ZoomOutMap(LayoutMap ^lm)
		{
			double tenPerWidth = (lm->Envelope->Maximum->X - lm->Envelope->Minimum->X) / 20;
			double tenPerHeight = (lm->Envelope->Maximum->Y - lm->Envelope->Minimum->Y) / 20;
			Geometries::Envelope ^envl = gcnew Geometries::Envelope();
			envl->Minimum->X = lm->Envelope->Minimum->X - tenPerWidth;
			envl->Minimum->Y = lm->Envelope->Minimum->Y - tenPerHeight;
			envl->Maximum->X = lm->Envelope->Maximum->X + tenPerWidth;
			envl->Maximum->Y = lm->Envelope->Maximum->Y + tenPerWidth;
			lm->Envelope = envl;
		}

		void LayoutControl::ZoomFullExtentMap(LayoutMap ^lm)
		{
			lm->ZoomToFullExtent();
		}

		void LayoutControl::ZoomFullViewExtentMap(LayoutMap ^lm)
		{
			lm->ZoomViewExtent();
		}

		void LayoutControl::PanMap(LayoutMap ^lm, float x, float y)
		{
			RectangleF ^mapOnScreen = PaperToScreen(lm->Rectangle);
			lm->PanMap((lm->Envelope->Width / mapOnScreen->Width) * x, (lm->Envelope->Height / mapOnScreen->Height) * -y);
		}

		void LayoutControl::DeleteSelected()
		{
			for each (LayoutElement ^le in _selectedLayoutElements->ToArray())
			{
				RemoveFromLayout(le);
			}
			Invalidate();
			OnSelectionChanged(nullptr);
		}

		void LayoutControl::InvertSelection()
		{
			List<LayoutElement^> ^unselected = _layoutElements->FindAll(gcnew System::Predicate<LayoutElement^>(this, &LayoutControl::AnonymousMethod1));
			_selectedLayoutElements->Clear();
			_selectedLayoutElements->InsertRange(0, unselected);
			OnSelectionChanged(nullptr);
			Invalidate();
		}

		Object ^LayoutControl::AnonymousMethod1(LayoutElement ^o)
		{
			return (_selectedLayoutElements->Contains(o) == false);
		}

		void LayoutControl::MoveSelectionUp()
		{
			if (_selectedLayoutElements->Count < 1)
			{
				return;
			}
			int index = _layoutElements->Count - 1;
			for each (LayoutElement ^le in _selectedLayoutElements)
			{
				if (index > _layoutElements->IndexOf(le))
				{
					index = _layoutElements->IndexOf(le);
				}
			}
			if (index == 0)
			{
				return;
			}

			for each (LayoutElement ^le in _selectedLayoutElements)
			{
				index = _layoutElements->IndexOf(le);
				_layoutElements->Remove(le);
				_layoutElements->Insert(index - 1, le);
			}
			OnSelectionChanged(nullptr);
			Invalidate();
		}

		void LayoutControl::MoveSelectionDown()
		{
			if (_selectedLayoutElements->Count < 1)
			{
				return;
			}
			int index = 0;
			array<int> ^indexArray = gcnew array<int>(_selectedLayoutElements->Count);
			for (int i = 0; i < _selectedLayoutElements->Count; i++)
			{
				indexArray[i] = _layoutElements->IndexOf(_selectedLayoutElements[i]);
				if (index < indexArray[i])
				{
					index = indexArray[i];
				}
			}
			if (index == _layoutElements->Count - 1)
			{
				return;
			}

			for (int i = 0; i < _selectedLayoutElements->Count; i++)
			{
				_layoutElements->Remove(_selectedLayoutElements[i]);
			}

			for (int i = 0; i < _selectedLayoutElements->Count; i++)
			{
				_layoutElements->Insert(indexArray[i] + 1, _selectedLayoutElements[i]);
			}
			OnSelectionChanged(nullptr);
			Invalidate();
		}

		void LayoutControl::SelectAll()
		{
			_selectedLayoutElements->Clear();
			_selectedLayoutElements->InsertRange(0, _layoutElements);
			OnSelectionChanged(nullptr);
			Invalidate();
		}

		void LayoutControl::AddElementWithMouse(LayoutElement ^le)
		{
			_elementToAddWithMouse = le;
			ClearSelection();
			_mouseMode = MouseMode::StartInsertNewElement;
			Cursor = Cursors::Cross;
		}

		LayoutElement ^LayoutControl::CreateMapElement()
		{
			return gcnew LayoutMap(_mapControl);
		}

		LayoutElement ^LayoutControl::CreateLegendElement()
		{
			return gcnew LayoutLegend();
		}

		LayoutElement ^LayoutControl::CreateScaleBarElement()
		{
			return gcnew LayoutScaleBar();

		}

		void LayoutControl::ConvertSelectedToBitmap()
		{
			for each (LayoutElement ^le in _selectedLayoutElements->ToArray())
			{
				if (dynamic_cast<LayoutBitmap^>(le) != nullptr)
				{
					continue;
				}

				SaveFileDialog ^sfd = gcnew SaveFileDialog();
				sfd->FileName = le->Name;
				sfd->Filter = "Portable Network Graphics (*.png)|*.png|Joint Photographic Experts Group (*.jpg)|*.jpg|Microsoft Bitmap (*.bmp)|*.bmp|Graphics Interchange Format (*.gif)|*.gif|Tagged Image File (*.tif)|*.tif";
				sfd->FilterIndex = 1;
				sfd->AddExtension = true;
				if (sfd->ShowDialog(this) == DialogResult::Cancel)
				{
					return;
				}
				ConvertElementToBitmap(le, sfd->FileName);
			}
		}

		void LayoutControl::ConvertElementToBitmap(LayoutElement ^le, String ^filename)
		{
			if (dynamic_cast<LayoutBitmap^>(le) != nullptr)
			{
				return;
			}
			Bitmap ^temp = gcnew Bitmap(Convert::ToInt32(le->Size.Width * 3), Convert::ToInt32(le->Size.Height * 3), System::Drawing::Imaging::PixelFormat::Format32bppArgb);
			temp->SetResolution(96, 96);
			temp->MakeTransparent();
			Graphics ^g = Graphics::FromImage(temp);
			g->PageUnit = GraphicsUnit::Pixel;
			g->ScaleTransform(300.0F / 100.0F, 300.0F / 100.0F);
			g->TranslateTransform(-le->LocationF->X,-le->LocationF->Y);
			le->Draw(g,true);
			delete g;
			temp->SetResolution(300, 300);
			temp->Save(filename);
			delete temp;
			LayoutBitmap ^newLb = gcnew LayoutBitmap();
			newLb->Rectangle = le->Rectangle;
			newLb->Name = le->Name;
			newLb->Filename = filename;
			_layoutElements->Insert(_layoutElements->IndexOf(le), newLb);
			_layoutElements->Remove(le);
			_selectedLayoutElements->Insert(_selectedLayoutElements->IndexOf(le), newLb);
			_selectedLayoutElements->Remove(le);
			OnSelectionChanged(nullptr);
			Invalidate();
		}

		void LayoutControl::AlignElements(List<LayoutElement^> ^elements, Alignments side, bool margin)
		{
			switch (side)
			{
				case Alignments::Left:
					if (margin)
					{
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = gcnew PointF(_printerSettings->DefaultPageSettings->Margins->Left, le->LocationF->Y);
						}
					}
					else
					{
						float leftMost = float::MaxValue;
						for each (LayoutElement ^le in elements)
						{
							if (le->LocationF.X < leftMost)
							{
								leftMost = le->LocationF.X;
							}
						}
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = gcnew PointF(leftMost, le->LocationF.Y);
						}
					}
					break;
				case Alignments::Right:
					if (margin)
					{
						float rightMost = PaperWidth - _printerSettings->DefaultPageSettings->Margins->Right;
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = gcnew PointF(rightMost - le->Size.Width, le->LocationF->Y);
						}
					}
					else
					{
						float rightMost = float::MinValue;
						for each (LayoutElement ^le in elements)
						{
							if (le->LocationF.X + le->Size.Width > rightMost)
							{
								rightMost = le->LocationF.X + le->Size.Width;
							}
						}
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(rightMost - le->Size.Width, le->LocationF.Y);
						}
					}
					break;
				case Alignments::Top:
					if (margin)
					{
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(le->LocationF.X, _printerSettings->DefaultPageSettings->Margins->Top);
						}
					}
					else
					{
						float topMost = float::MaxValue;
						for each (LayoutElement ^le in elements)
						{
							if (le->LocationF.Y < topMost)
							{
								topMost = le->LocationF.Y;
							}
						}
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(le->LocationF.X, topMost);
						}
					}
					break;
				case Alignments::Bottom:
					if (margin)
					{
						float bottomMost = PaperHeight - _printerSettings->DefaultPageSettings->Margins->Bottom;
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(le->LocationF.X, bottomMost - le->Size.Height);
						}
					}
					else
					{
						float bottomMost = float::MinValue;
						for each (LayoutElement ^le in elements)
						{
							if (le->LocationF.Y + le->Size.Height > bottomMost)
							{
								bottomMost = le->LocationF.Y + le->Size.Height;
							}
						}
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(le->LocationF.X, bottomMost - le->Size.Height);
						}
					}
					break;

				case Alignments::Horizontal:
					if (margin)
					{
						float centerHor = PaperWidth / 2.0F;
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(centerHor - (le->Size.Width / 2.0F), le->LocationF.Y);
						}
					}
					else
					{
						float centerHor = 0;
						float widest = 0;
						for each (LayoutElement ^le in elements)
						{
							if (le->Size.Width > widest)
							{
								widest = le->Size.Width;
								centerHor = le->LocationF.X + (widest / 2.0F);
							}
						}
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(centerHor - (le->Size.Width / 2.0F), le->LocationF.Y);
						}
					}
					break;
				case Alignments::Vertical:
					if (margin)
					{
						float centerVer = PaperHeight / 2.0F;
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(le->LocationF.X, centerVer - (le->Size.Height / 2.0F));
						}
					}
					else
					{
						float centerVer = 0;
						float tallest = 0;
						for each (LayoutElement ^le in elements)
						{
							if (le->Size.Height > tallest)
							{
								tallest = le->Size.Height;
								centerVer = le->LocationF.Y + (tallest / 2.0F);
							}
						}
						for each (LayoutElement ^le in elements)
						{
							le->LocationF = PointF(le->LocationF.X, centerVer - (le->Size.Height / 2.0F));
						}
					}
					break;
			}
		}

		void LayoutControl::MatchElementsSize(List<LayoutElement^> ^elements, Fit axis, bool margin)
		{
			if (axis == Fit::Width)
			{
				if (margin)
				{
					float newWidth = PaperWidth - _printerSettings->DefaultPageSettings->Margins->Left - _printerSettings->DefaultPageSettings->Margins->Right;
					for each (LayoutElement ^le in elements)
					{
						le->Size = SizeF(newWidth, le->Size.Height);
					}
				}
				else
				{
					float newWidth = 0;
					for each (LayoutElement ^le in elements)
					{
						if (le->Size.Width > newWidth)
						{
							newWidth = le->Size.Width;
						}
					}
					for each (LayoutElement ^le in elements)
					{
						le->Size = gcnew SizeF(newWidth, le->Size.Height);
					}
				}
			}
			else
			{
				if (margin)
				{
					float newHeight = PaperHeight - _printerSettings->DefaultPageSettings->Margins->Top - _printerSettings->DefaultPageSettings->Margins->Bottom;
					for each (LayoutElement ^le in elements)
					{
						le->Size = gcnew SizeF(le->Size.Width, newHeight);
					}
				}
				else
				{
					float newHeight = 0;
					for each (LayoutElement ^le in elements)
					{
						if (le->Size.Height > newHeight)
						{
							newHeight = le->Size.Height;
						}
					}
					for each (LayoutElement ^le in elements)
					{
						le->Size = gcnew SizeF(le->Size.Width, newHeight);
					}
				}
			}
		}

		PointF ^LayoutControl::ScreenToPaper(PointF ^screen)
		{
			return ScreenToPaper(screen->X, screen->Y);
		}

		PointF ^LayoutControl::ScreenToPaper(float screenX, float screenY)
		{
			float paperX = (screenX - _paperLocation->X) / _zoom / 96.0F * 100.0F;
			float paperY = (screenY - _paperLocation->Y) / _zoom / 96.0F * 100.0F;
			return (gcnew PointF(paperX, paperY));
		}

		RectangleF ^LayoutControl::ScreenToPaper(RectangleF ^screen)
		{
			return ScreenToPaper(screen->X, screen->Y, screen->Width, screen->Height);
		}

		RectangleF ^LayoutControl::ScreenToPaper(float screenX, float screenY, float screenW, float screenH)
		{
			PointF ^paperTL = ScreenToPaper(screenX, screenY);
			PointF ^paperBR = ScreenToPaper(screenX + screenW, screenY + screenH);
			return gcnew RectangleF(paperTL->X, paperTL->Y, paperBR->X - paperTL->X, paperBR->Y - paperTL->Y);
		}

		PointF ^LayoutControl::PaperToScreen(PointF ^paper)
		{
			return PaperToScreen(paper->X, paper->Y);
		}

		PointF ^LayoutControl::PaperToScreen(float paperX, float paperY)
		{
			float screenX = (paperX / 100.0F * 96.0F * _zoom) + _paperLocation->X;
			float screenY = (paperY / 100.0F * 96.0F * _zoom) + _paperLocation->Y;
			return (gcnew PointF(screenX, screenY));
		}

		RectangleF ^LayoutControl::PaperToScreen(RectangleF ^paper)
		{
			return PaperToScreen(paper->X, paper->Y, paper->Width, paper->Height);
		}

		RectangleF ^LayoutControl::PaperToScreen(float paperX, float paperY, float paperW, float paperH)
		{
			PointF ^screenTL = PaperToScreen(paperX, paperY);
			PointF ^screenBR = PaperToScreen(paperX + paperW, paperY + paperH);
			return gcnew RectangleF(screenTL->X, screenTL->Y, screenBR->X - screenTL->X, screenBR->Y - screenTL->Y);
		}

		void LayoutControl::CenterPaperOnPoint(PointF ^centerPoint)
		{
			PointF ^paperCenterOnScreen = PaperToScreen(centerPoint);
			float diffX = paperCenterOnScreen->X - ((Width - _vScrollBar->Width - 4) / 2.0F);
			float diffY = paperCenterOnScreen->Y - ((Height - _hScrollBar->Height - 4) / 2.0F);

			_paperLocation->X = _paperLocation->X - diffX;
			_paperLocation->Y = _paperLocation->Y - diffY;

			UpdateScrollBars();
			Invalidate();
		}

		void LayoutControl::UpdateScrollBars()
		{
			RectangleF ^papVisRect = ScreenToPaper(0.0F, 0.0F, Width, Height);
			_hScrollBar->Minimum = -Convert::ToInt32(PaperWidth * 96 / 100.0 * _zoom);
			_hScrollBar->Maximum = Convert::ToInt32(PaperWidth * 96 / 100.0 * _zoom) + Convert::ToInt32(papVisRect->Width) / 2;
			_hScrollBar->LargeChange = Convert::ToInt32(papVisRect->Width) / 2;
			if (Convert::ToInt32(papVisRect->X / 2) < _hScrollBar->Minimum)
			{
				_hScrollBar->Value = _hScrollBar->Minimum;
			}
			else if (Convert::ToInt32(papVisRect->X / 2) > _hScrollBar->Maximum - _hScrollBar->LargeChange)
			{
				_hScrollBar->Value = _hScrollBar->Maximum - _hScrollBar->LargeChange;
			}
			else
			{
				_hScrollBar->Value = Convert::ToInt32(papVisRect->X / 2);
			}

			_vScrollBar->Minimum = -Convert::ToInt32(PaperHeight * 96 / 100.0 * _zoom);
			_vScrollBar->Maximum = Convert::ToInt32(PaperHeight * 96 / 100.0 * _zoom) + Convert::ToInt32(papVisRect->Height) / 2;
			_vScrollBar->LargeChange = Convert::ToInt32(papVisRect->Height) / 2;
			if (Convert::ToInt32(papVisRect->Y / 2) < _vScrollBar->Minimum)
			{
				_vScrollBar->Value = _vScrollBar->Minimum;
			}
			else if (Convert::ToInt32(papVisRect->Y / 2) > _vScrollBar->Maximum - _vScrollBar->LargeChange)
			{
				_vScrollBar->Value = _vScrollBar->Maximum - _vScrollBar->LargeChange;
			}
			else
			{
				_vScrollBar->Value = Convert::ToInt32(papVisRect->Y / 2);
			}
		}

		Edge LayoutControl::IntersectElementEdge(RectangleF ^screen, PointF ^pt, float limit)
		{
			RectangleF ^ptRect = gcnew RectangleF(pt->X - limit,pt->Y - limit,2.0F * limit, 2.0F * limit);
			if ((pt->X >= screen->X - limit && pt->X <= screen->X + limit) && (pt->Y >= screen->Y - limit && pt->Y <= screen->Y + limit))
			{
				return Edge::TopLeft;
			}
			if ((pt->X >= screen->X + screen->Width - limit && pt->X <= screen->X + screen->Width + limit) && (pt->Y >= screen->Y - limit && pt->Y <= screen->Y + limit))
			{
				return Edge::TopRight;
			}
			if ((pt->X >= screen->X + screen->Width - limit && pt->X <= screen->X + screen->Width + limit) && (pt->Y >= screen->Y + screen->Height - limit && pt->Y <= screen->Y + screen->Height + limit))
			{
				return Edge::BottomRight;
			}
			if ((pt->X >= screen->X - limit && pt->X <= screen->X + limit) && (pt->Y >= screen->Y + screen->Height - limit && pt->Y <= screen->Y + screen->Height + limit))
			{
				return Edge::BottomLeft;
			}
			if (ptRect->IntersectsWith(RectangleF(screen->X, screen->Y, screen->Width, 1.0F)))
			{
				return Edge::Top;
			}
			if (ptRect->IntersectsWith(RectangleF(screen->X, screen->Y, 1.0F, screen->Height)))
			{
				return Edge::Left;
			}
			if (ptRect->IntersectsWith(RectangleF(screen->X, screen->Y + screen->Height, screen->Width, 1.0F)))
			{
				return Edge::Bottom;
			}
			if (ptRect->IntersectsWith(RectangleF(screen->X + screen->Width, screen->Y, 1.0F, screen->Height)))
			{
				return Edge::Right;
			}
			return Edge::None;
		}

		void LayoutControl::OnPaint(PaintEventArgs ^e)
		{
			//Deal with invalidate rectangles that have a size of 0
			if ((e->ClipRectangle.Width <= 0) || (e->ClipRectangle.Height <= 0))
			{
				return;
			}

			//Store the cursor so we can show an hour glass while drawing
			System::Windows::Forms::Cursor ^oldCursor = Cursor;

			//Updates the invalidation rectangle to be a bit bigger to deal with overlaps
			Rectangle invalRect = Rectangle::Inflate(e->ClipRectangle, 5, 5);
			if (invalRect.X < 0)
			{
				invalRect.X = 0;
			}
			if (invalRect.Y < 0)
			{
				invalRect.Y = 0;
			}

			//We paint to a temporary buffer to avoid flickering
			Bitmap ^tempBuffer = gcnew Bitmap(invalRect.Width, invalRect.Height, System::Drawing::Imaging::PixelFormat::Format24bppRgb);
			Graphics ^graph = Graphics::FromImage(tempBuffer);
			graph->TranslateTransform(-invalRect.X, -invalRect.Y);
			graph->SmoothingMode = this->_drawingQuality;

			//Fills the background with dark grey
			graph->FillRectangle(Brushes::DarkGray, invalRect);

			//This code draws the paper
			Stopwatch ^sw = gcnew Stopwatch();
			sw->Start();
			RectangleF ^paperRect = PaperToScreen(0.0F, 0.0F, PaperWidth, PaperHeight);
			graph->FillRectangle(Brushes::White, paperRect->X, paperRect->Y, paperRect->Width, paperRect->Height);
			graph->DrawRectangle(Pens::Black, paperRect->X, paperRect->Y, paperRect->Width, paperRect->Height);
			if (_showMargin)
			{
				paperRect = PaperToScreen(_printerSettings->DefaultPageSettings->Margins->Left, _printerSettings->DefaultPageSettings->Margins->Top, (PaperWidth - _printerSettings->DefaultPageSettings->Margins->Left - _printerSettings->DefaultPageSettings->Margins->Right), (PaperHeight - _printerSettings->DefaultPageSettings->Margins->Top - _printerSettings->DefaultPageSettings->Margins->Bottom));
				graph->DrawRectangle(Pens::LightGray, paperRect->X, paperRect->Y, paperRect->Width, paperRect->Height);
			}
			sw->Stop();
			Debug::WriteLine("Time to draw paper: " + sw->ElapsedMilliseconds);

			//Draws the layout elements
			System::Drawing::Region ^oldClip = graph->Clip;
			LayoutElement ^le;
			for (int i = LayoutElements->Count - 1; i >= 0; i--)
			{
				le = LayoutElements[i];

				//This code deals with drawins a map when its panning
				if (_mouseMode == MouseMode::PanMap && _selectedLayoutElements->Contains(le) && dynamic_cast<LayoutMap^>(le) != nullptr && _selectedLayoutElements->Count == 1)
				{
					graph->TranslateTransform(_paperLocation->X + _mouseBox->Width, _paperLocation->Y + _mouseBox->Height);
					graph->ScaleTransform(96.0F / 100.0F * _zoom, 96.0F / 100.0F * _zoom);
					graph->Clip = gcnew System::Drawing::Region(le->Rectangle);
					le->Draw(graph, false);
					graph->ResetTransform();
					graph->TranslateTransform(-invalRect->X, -invalRect->Y);
					graph->Clip = oldClip;
				}
				//This code draws the selected elements
				else if (_selectedLayoutElements->Contains(LayoutElements[i]) && _resizeTempBitmap != nullptr)
				{
					RectangleF ^papRect = PaperToScreen(_selectedLayoutElements[0]->Rectangle);
					Rectangle clipRect = Rectangle(Convert::ToInt32(papRect->X), Convert::ToInt32(papRect->Y), Convert::ToInt32(papRect->Width), Convert::ToInt32(papRect->Height));

					//If its stretch to fit just scale it
					if (_selectedLayoutElements[0]->ResizeStyle == ResizeStyle::StretchToFit)
					{
						graph->DrawImage(_resizeTempBitmap, clipRect);
					}

					//If there is no scaling we just draw it with a clipping rectangle
					else if (_selectedLayoutElements[0]->ResizeStyle == ResizeStyle::NoScaling)
					{
						graph->Clip = gcnew System::Drawing::Region(clipRect);
						graph->DrawImageUnscaled(_resizeTempBitmap, clipRect);
						graph->Clip = oldClip;
					}
				}
				else
				{
					graph->TranslateTransform(_paperLocation->X, _paperLocation->Y);
					graph->ScaleTransform(96.0F / 100.0F * _zoom, 96.0F / 100.0F * _zoom);
					graph->Clip = gcnew System::Drawing::Region(le->Rectangle);
					le->Draw(graph, false);
					graph->ResetTransform();
					graph->TranslateTransform(-invalRect.X, -invalRect->Y);
					graph->Clip = oldClip;
				}
			}


			//Draws the selection rectangle around each selected item
			Pen ^selectionPen = gcnew Pen(Color::Black,1.0F);
			selectionPen->DashPattern = gcnew array<float> {2.0F, 1.0F};
			selectionPen->DashCap = DashCap::Round;
			for each (LayoutElement ^layoutEl in _selectedLayoutElements)
			{
				RectangleF ^leRect = PaperToScreen(layoutEl->Rectangle);
				graph->DrawRectangle(selectionPen, Convert::ToInt32(leRect->X),Convert::ToInt32(leRect->Y), Convert::ToInt32(leRect->Width), Convert::ToInt32(leRect->Height));
			}

			//If the users is dragging a select box or an insert box we draw it here
			if (_mouseMode == MouseMode::CreateSelection || _mouseMode == MouseMode::InsertNewElement)
			{
				Color ^boxColor;
				if (_mouseMode == MouseMode::CreateSelection)
				{
					boxColor = SystemColors::Highlight;
				}
				else
				{
					boxColor = Color::Orange;
				}

				Pen ^outlinePen = gcnew Pen(boxColor);
				SolidBrush ^highlightBrush = gcnew SolidBrush(Color::FromArgb(30, boxColor));
				graph->FillRectangle(highlightBrush, _mouseBox->X, _mouseBox->Y, _mouseBox->Width - 1, _mouseBox->Height - 1);
				graph->DrawRectangle(outlinePen, _mouseBox->X, _mouseBox->Y, _mouseBox->Width - 1, _mouseBox->Height - 1);

				//garbage collection
				delete highlightBrush;
			}

			//Draws the temporary bitmap to the screen
			e->Graphics->SmoothingMode = _drawingQuality;
			e->Graphics.DrawImage(tempBuffer, invalRect, gcnew RectangleF(0.0f,0.0f,invalRect->Width,invalRect->Height), GraphicsUnit::Pixel);

			//Garbage collection
			delete tempBuffer;
			delete graph;

			//resets the cursor cuz some times it get jammed
			Cursor = oldCursor;

		}

		void LayoutControl::OnPaintBackground(PaintEventArgs ^e)
		{
		}

		void LayoutControl::LeInvalidated(Object ^sender, EventArgs ^e)
		{
			if (_suppressLEinvalidate)
			{
				return;
			}
			Invalidate();
		}

		void LayoutControl::LayoutControl_Resize(Object ^sender, EventArgs ^e)
		{
			PointF ^paperTLPixel = PaperToScreen(gcnew PointF(0, 0));
			PointF ^paperBRPixel = PaperToScreen(gcnew PointF(PaperWidth, PaperHeight));
			SizeF ^paperSizeScreen = gcnew SizeF(paperBRPixel->X - paperTLPixel->X, paperBRPixel->Y - paperTLPixel->Y);

			//Sets up the vertical scroll bars
			if (paperSizeScreen->Width <= (Width - _vScrollBar->Width - 4))
			{
				_paperLocation->X = (Width - _vScrollBar->Width - 4 - paperSizeScreen->Width) / 2.0F;
			}
			else
			{
				_paperLocation->X = 0;
			}

			//Sets up the horizontal scroll bar
			if (paperSizeScreen->Height <= (Height - _hScrollBar->Height - 4))
			{
				_paperLocation->Y = (Height - _hScrollBar->Height - 4 - paperSizeScreen->Height) / 2.0F;
			}
			else
			{
				_paperLocation->Y = 0;
			}

			UpdateScrollBars();

			//Invalidate the whole thing since we are moving this around
			Invalidate();
		}

		void LayoutControl::vScrollBar_Scroll(Object ^sender, ScrollEventArgs ^e)
		{
			_paperLocation->Y = _paperLocation->Y + (e->OldValue - e->NewValue);
			Invalidate();
		}

		void LayoutControl::hScrollBar_Scroll(Object ^sender, ScrollEventArgs ^e)
		{
			_paperLocation->X = _paperLocation->X + (e->OldValue - e->NewValue);
			Invalidate();
		}

		void LayoutControl::LayoutControl_KeyUp(Object ^sender, KeyEventArgs ^e)
		{
			switch (e->KeyCode)
			{
			case Keys::Delete:
					DeleteSelected();
					break;
			case Keys::F5:
					RefreshElements();
					break;
				default:
					break;
			}
		}

		void LayoutControl::LayoutControl_MouseDown(Object ^sender, MouseEventArgs ^e)
		{
			//When the user clicks down we start tracking the mouses location
			_mouseStartPoint = gcnew PointF(e->X, e->Y);
			_lastMousePoint = gcnew PointF(e->X, e->Y);
			PointF ^mousePointPaper = ScreenToPaper(_mouseStartPoint);

			//Deals with left buttons clicks
			if (e->Button == MouseButtons::Left)
			{
				switch (_mouseMode)
				{
					case MouseMode::Default:

						//Handles resizing stuff
						if (_resizeSelectedEdge != Edge::None)
						{
							_mouseMode = MouseMode::ResizeSelected;
							_selectedLayoutElements[0]->Resizing = true;
							if (_selectedLayoutElements[0]->ResizeStyle != ResizeStyle::HandledInternally)
							{
								RectangleF ^selecteScreenRect = PaperToScreen(_selectedLayoutElements[0]->Rectangle);
								_resizeTempBitmap = gcnew Bitmap(Convert::ToInt32(selecteScreenRect->Width), Convert::ToInt32(selecteScreenRect->Height),System::Drawing::Imaging::PixelFormat::Format32bppArgb);
								Graphics ^graph = Graphics::FromImage(_resizeTempBitmap);
								graph->SmoothingMode = _drawingQuality;
								graph->ScaleTransform(96.0F / 100.0F * _zoom, 96.0F / 100.0F * _zoom);
								graph->TranslateTransform(-_selectedLayoutElements[0]->Rectangle.X, -_selectedLayoutElements[0]->Rectangle->Y);
								_selectedLayoutElements[0]->Draw(graph, false);
								delete graph;
							}
							return;
						}

						//Starts moving selected elements
						if (ModifierKeys != Keys->Control)
						{
							for each (LayoutElement ^le in _selectedLayoutElements)
							{
								if (le->IntersectsWith(mousePointPaper))
								{
									_mouseMode = MouseMode::MoveSelection;
									Cursor = Cursors::SizeAll;
									return;
								}
							}
						}

						//Starts the selection code.
						_mouseMode = MouseMode::CreateSelection;
						_mouseBox = gcnew RectangleF(e->X, e->Y, 0.0F, 0.0F);
						break;

					//Start drag rectangle insert new element
					case MouseMode::StartInsertNewElement:
						_mouseMode = MouseMode::InsertNewElement;
						_mouseBox = gcnew RectangleF(e->X, e->Y, 0.0F, 0.0F);
						break;

					//Starts the pan mode for the map
					case MouseMode::StartPanMap:
						_mouseMode = MouseMode::PanMap;
						_mouseBox = gcnew RectangleF(e->X, e->Y, 0.0F, 0.0F);
						break;
				}
			}

			//Deals with right button clicks
			if (e->Button == MouseButtons::Right)
			{
				switch (_mouseMode)
				{
					//If the user was in insert mode we cancel it
					case(MouseMode::StartInsertNewElement):
						_mouseMode = MouseMode::Default;
						_elementToAddWithMouse = nullptr;
						Cursor = Cursors::Default;
						break;
				}
			}
		}

		void LayoutControl::LayoutControl_MouseUp(Object ^sender, MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons::Left)
			{
				//Handles various different mouse modes
				switch (_mouseMode)
				{
					//If we are dealing with a selection we look here
					case MouseMode::CreateSelection:
					{
						PointF ^selectBoxTL = ScreenToPaper(_mouseBox->Location);
						PointF ^selectBoxBR = ScreenToPaper(_mouseBox->Location.X + _mouseBox->Width, _mouseBox->Location->Y + _mouseBox->Height);
						RectangleF ^selectBoxPaper = gcnew RectangleF(selectBoxTL->X, selectBoxTL->Y, selectBoxBR->X - selectBoxTL->X, selectBoxBR->Y - selectBoxTL->Y);

						if (ModifierKeys == Keys->Control)
						{
							for each (LayoutElement ^le in _layoutElements)
							{
								if (le->IntersectsWith(selectBoxPaper))
								{
									if (_selectedLayoutElements->Contains(le))
									{
										_selectedLayoutElements->Remove(le);
									}
									else
									{
										_selectedLayoutElements->Add(le);
									}
									//If the box is just a point only select the top most
									if (_mouseBox->Width <= 1 && _mouseBox->Height <= 1)
									{
										break;
									}
								}
							}
						}
						else
						{
							_selectedLayoutElements->Clear();
							for each (LayoutElement ^le in _layoutElements)
							{
								if (le->IntersectsWith(selectBoxPaper))
								{
									_selectedLayoutElements->Add(le);
									//If the box is just a point only select the top most
									if (_mouseBox->Width <= 1 && _mouseBox->Height <= 1)
									{
										break;
									}
								}
							}
						}
						OnSelectionChanged(nullptr);
						_mouseMode = MouseMode::Default;
						Invalidate();
						break;

					//Stops moving the selection
					}
					case MouseMode::MoveSelection:
						_mouseMode = MouseMode::Default;
						Cursor = Cursors::Default;
						break;

					//Turns of resize 
					case MouseMode::ResizeSelected:
						if (_resizeTempBitmap != nullptr)
						{
							delete _resizeTempBitmap;
						}
						_resizeTempBitmap = nullptr;
						_mouseMode = MouseMode::Default;
						Cursor = Cursors::Default;
						Invalidate(gcnew System::Drawing::Region(PaperToScreen(_selectedLayoutElements[0]->Rectangle)));
						_selectedLayoutElements[0]->Resizing = false;
						_selectedLayoutElements[0]->Size = _selectedLayoutElements[0]->Size;
						break;

					case MouseMode::InsertNewElement:
						if (_mouseBox->Width == 0)
						{
							_mouseBox->Width = 200;
						}
						if (_mouseBox->Height == 0)
						{
							_mouseBox->Height = 100;
						}
						if (_mouseBox->Width < 0)
						{
							_mouseBox->X = _mouseBox->X + _mouseBox->Width;
							_mouseBox->Width = -_mouseBox->Width;
						}
						if (_mouseBox->Height < 0)
						{
							_mouseBox->Y = _mouseBox->Y + _mouseBox->Height;
							_mouseBox->Height = -_mouseBox->Height;
						}
						_elementToAddWithMouse.Rectangle = ScreenToPaper(_mouseBox);
						AddToLayout(_elementToAddWithMouse);
						AddToSelection(_elementToAddWithMouse);
						_elementToAddWithMouse = nullptr;
						_mouseMode = MouseMode::Default;
						_mouseBox->Inflate(5, 5);
						Invalidate(gcnew System::Drawing::Region(_mouseBox));
						break;

					case MouseMode::PanMap:
						if (_mouseBox->Width != 0 || _mouseBox->Height != 0)
						{
							PanMap(dynamic_cast<LayoutMap^>(_selectedLayoutElements[0]), _mouseBox->Width, _mouseBox->Height);
						}
						_mouseMode = MouseMode::StartPanMap;
						break;

					case MouseMode::Default:
						break;
				}
			}
			else if (e->Button == MouseButtons::Right)
			{
				switch (_mouseMode)
				{
					case MouseMode::Default:
						if (_selectedLayoutElements->Count < 1)
						{
							for (int i = 0; i < _contextMenuRight->MenuItems->Count; i++)
							{
								_contextMenuRight->MenuItems[i]->Enabled = false;
							}
						}
						else if (_selectedLayoutElements->Count == 1)
						{
							_cMnuSelAli->Enabled = false;
							_cMnuSelFit->Enabled = false;
						}
						_contextMenuRight->Show(this, e->Location);
						for (int i = 0; i < _contextMenuRight->MenuItems->Count; i++)
						{
							_contextMenuRight->MenuItems[i]->Enabled = true;
						}
						break;
				}
			}
		}

		void LayoutControl::LayoutControl_MouseMove(Object ^sender, MouseEventArgs ^e)
		{
			//The amount the mouse moved since the last time
			float deltaX = _lastMousePoint->X - e->X;
			float deltaY = _lastMousePoint->Y - e->Y;
			_lastMousePoint = e->Location;

			//Handles various different mouse modes
			switch (_mouseMode)
			{
				//Deals with inserting new elements
				case MouseMode::InsertNewElement:

				//Deals with creating a selections
				case MouseMode::CreateSelection:
					Invalidate(gcnew System::Drawing::Region(_mouseBox));
					_mouseBox->Width = Math::Abs(_mouseStartPoint->X - e->X);
					_mouseBox->Height = Math::Abs(_mouseStartPoint->Y - e->Y);
					_mouseBox->X = Math::Min(_mouseStartPoint->X, (float)e->X);
					_mouseBox->Y = Math::Min(_mouseStartPoint->Y, (float)e->Y);
					Invalidate(gcnew System::Drawing::Region(_mouseBox));
					break;

				//Deals with moving the selection
				case MouseMode::MoveSelection:
					_suppressLEinvalidate = true;
					for each (LayoutElement ^le in _selectedLayoutElements)
					{
						RectangleF ^invalRect = PaperToScreen(le->Rectangle);
						invalRect->Inflate(5.0F, 5.0F);
						Invalidate(gcnew System::Drawing::Region(invalRect));
						PointF ^elementLocScreen = PaperToScreen(le->LocationF);
						le->LocationF = ScreenToPaper(elementLocScreen->X - deltaX, elementLocScreen->Y - deltaY);
						invalRect = PaperToScreen(le->Rectangle);
						invalRect->Inflate(5.0F, 5.0F);
						Invalidate(gcnew System::Drawing::Region(invalRect));
						Update();
					}
					_suppressLEinvalidate = false;
					break;

				//This handle mouse movement when in resize mode
				case MouseMode::ResizeSelected:
				{
					_suppressLEinvalidate = true;
					RectangleF ^oldScreenRect = PaperToScreen(_selectedLayoutElements[0]->Rectangle);
					oldScreenRect->Inflate(5.0F, 5.0F);
					Invalidate(gcnew System::Drawing::Region(oldScreenRect));
					oldScreenRect = PaperToScreen(_selectedLayoutElements[0]->Rectangle);
					switch (_resizeSelectedEdge)
					{
						case Edge::TopLeft:
							oldScreenRect->X = oldScreenRect->X - deltaX;
							oldScreenRect->Y = oldScreenRect->Y - deltaY;
							oldScreenRect->Width = oldScreenRect->Width + deltaX;
							oldScreenRect->Height = oldScreenRect->Height + deltaY;
							break;
						case Edge::Top:
							oldScreenRect->Y = oldScreenRect->Y - deltaY;
							oldScreenRect->Height = oldScreenRect->Height + deltaY;
							break;
						case Edge::TopRight:
							oldScreenRect->Y = oldScreenRect->Y - deltaY;
							oldScreenRect->Height = oldScreenRect->Height + deltaY;
							oldScreenRect->Width = oldScreenRect->Width - deltaX;
							break;
						case Edge::Right:
							oldScreenRect->Width = oldScreenRect->Width - deltaX;
							break;
						case Edge::BottomRight:
							oldScreenRect->Width = oldScreenRect->Width - deltaX;
							oldScreenRect->Height = oldScreenRect->Height - deltaY;
							break;
						case Edge::Bottom:
							oldScreenRect->Height = oldScreenRect->Height - deltaY;
							break;
						case Edge::BottomLeft:
							oldScreenRect->X = oldScreenRect->X - deltaX;
							oldScreenRect->Width = oldScreenRect->Width + deltaX;
							oldScreenRect->Height = oldScreenRect->Height - deltaY;
							break;
						case Edge::Left:
							oldScreenRect->X = oldScreenRect->X - deltaX;
							oldScreenRect->Width = oldScreenRect->Width + deltaX;
							break;
					}
					_selectedLayoutElements[0].Rectangle = ScreenToPaper(oldScreenRect);
					 oldScreenRect->Inflate(5.0F, 5.0F);
					Invalidate(gcnew System::Drawing::Region(oldScreenRect));
					Update();
					_suppressLEinvalidate = false;
					break;

				}
				case MouseMode::StartPanMap:
					if (_selectedLayoutElements->Count == 1 && dynamic_cast<LayoutMap^>(_selectedLayoutElements[0]) != nullptr)
					{
						if (_selectedLayoutElements[0]->IntersectsWith(ScreenToPaper(e->X * 1.0F, e->Y * 1.0F)))
						{
							Cursor = gcnew Cursor(TopoGraphicxGIS::Images::Pan->Handle);
						}
						else
						{
							Cursor = Cursors::Default;
						}
					}
					break;

				case MouseMode::PanMap:
					_mouseBox->Width = e->X - _mouseStartPoint->X;
					_mouseBox->Height = e->Y - _mouseStartPoint->Y;
					Invalidate(gcnew System::Drawing::Region(PaperToScreen(_selectedLayoutElements[0]->Rectangle)));
					break;

				case MouseMode::Default:

					//If theres only one element selected and were on its edge change the cursor to the resize cursor
					if (_selectedLayoutElements->Count == 1)
					{
						_resizeSelectedEdge = IntersectElementEdge(PaperToScreen(_selectedLayoutElements[0]->Rectangle), gcnew PointF(e->X, e->Y), 3.0F);
						switch (_resizeSelectedEdge)
						{
							case Edge::TopLeft:
							case Edge::BottomRight:
								Cursor = Cursors::SizeNWSE;
								break;
							case Edge::Top:
							case Edge::Bottom:
								Cursor = Cursors::SizeNS;
								break;
							case Edge::TopRight:
							case Edge::BottomLeft:
								Cursor = Cursors::SizeNESW;
								break;
							case Edge::Left:
							case Edge::Right:
								Cursor = Cursors::SizeWE;
								break;
							case Edge::None:
								Cursor = Cursors::Default;
								break;
						}
					}
					break;
			}
		}

		void LayoutControl::OnFilenameChanged(EventArgs ^e)
		{
			FilenameChanged(this, e);
		}

		void LayoutControl::OnZoomChanged(EventArgs ^e)
		{
			ZoomChanged(this, e);
		}

		void LayoutControl::OnSelectionChanged(EventArgs ^e)
		{
			if (_layoutMapToolStrip != nullptr)
			{
				if (_selectedLayoutElements->Count == 1 && dynamic_cast<LayoutMap^>(_selectedLayoutElements[0]) != nullptr)
				{
					_layoutMapToolStrip->Enabled = true;
				}
				else
				{
					_layoutMapToolStrip->Enabled = false;
					if (_mouseMode == MouseMode::StartPanMap || _mouseMode == MouseMode::PanMap)
					{
						_mouseMode = MouseMode::Default;
					}
				}
			}

			SelectionChanged(this, e);
		}

		void LayoutControl::OnElementsChanged(EventArgs ^e)
		{
			ElementsChanged(this, e);
		}

		void LayoutControl::cMnuMoveUp_Click(Object ^sender, EventArgs ^e)
		{
			MoveSelectionUp();
		}

		void LayoutControl::cMnuMoveDown_Click(Object ^sender, EventArgs ^e)
		{
			MoveSelectionDown();
		}

		void LayoutControl::cMnuDelete_Click(Object ^sender, EventArgs ^e)
		{
			DeleteSelected();
		}

		void LayoutControl::cMnuSelLeft_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Left, false);
		}

		void LayoutControl::cMnuSelRight_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Right, false);
		}

		void LayoutControl::cMnuMargLeft_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Left, true);
		}

		void LayoutControl::cMnuMargRight_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Right, true);
		}

		void LayoutControl::cMnuMargTop_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Top, true);
		}

		void LayoutControl::cMnuMargBottom_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Bottom, true);
		}

		void LayoutControl::cMnuSelTop_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Top, false);
		}

		void LayoutControl::cMnuSelBottom_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Bottom, false);
		}

		void LayoutControl::cMnuSelHor_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Horizontal, false);
		}

		void LayoutControl::cMnuSelVert_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Vertical, false);
		}

		void LayoutControl::cMnuMargHor_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Horizontal, true);
		}

		void LayoutControl::cMnuMargVert_Click(Object ^sender, EventArgs ^e)
		{
			AlignElements(_selectedLayoutElements, Alignments::Vertical, true);
		}

		void LayoutControl::cMnuSelWidth_Click(Object ^sender, EventArgs ^e)
		{
			MatchElementsSize(_selectedLayoutElements, Fit::Width, false);
			AlignElements(_selectedLayoutElements, Alignments::Horizontal, false);
		}

		void LayoutControl::cMnuSelHeight_Click(Object ^sender, EventArgs ^e)
		{
			MatchElementsSize(_selectedLayoutElements, Fit::Height, false);
			AlignElements(_selectedLayoutElements, Alignments::Vertical, false);
		}

		void LayoutControl::cMnuMargWidth_Click(Object ^sender, EventArgs ^e)
		{
			MatchElementsSize(_selectedLayoutElements, Fit::Width, true);
			AlignElements(_selectedLayoutElements, Alignments::Horizontal, true);
		}

		void LayoutControl::cMnuMargHeight_Click(Object ^sender, EventArgs ^e)
		{
			MatchElementsSize(_selectedLayoutElements, Fit::Height, true);
			AlignElements(_selectedLayoutElements, Alignments::Vertical, true);
		}

		void LayoutControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void LayoutControl::InitializeComponent()
		{
			this->_hScrollBarPanel = gcnew System::Windows::Forms::Panel();
			this->_hScrollBar = gcnew System::Windows::Forms::HScrollBar();
			this->_vScrollBar = gcnew System::Windows::Forms::VScrollBar();
			this->_contextMenuRight = gcnew System::Windows::Forms::ContextMenu();
			this->_cMnuMoveUp = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMoveDown = gcnew System::Windows::Forms::MenuItem();
			this->_menuItem2 = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelAli = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelLeft = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelRight = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelTop = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelBottom = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelHor = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelVert = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMarAli = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargLeft = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargRight = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargTop = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargBottom = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargHor = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargVert = gcnew System::Windows::Forms::MenuItem();
			this->_menuItem19 = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelFit = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelWidth = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelHeight = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMarFit = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargWidth = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargHeight = gcnew System::Windows::Forms::MenuItem();
			this->_menuItem4 = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuDelete = gcnew System::Windows::Forms::MenuItem();
			this->_hScrollBarPanel->SuspendLayout();
			this->SuspendLayout();
			// 
			// _hScrollBarPanel
			// 
			this->_hScrollBarPanel->Controls->Add(this->_hScrollBar);
			this->_hScrollBarPanel->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->_hScrollBarPanel->Location = System::Drawing::Point(0, 394);
			this->_hScrollBarPanel->Name = "_hScrollBarPanel";
			this->_hScrollBarPanel->Size = System::Drawing::Size(424, 16);
			this->_hScrollBarPanel->TabIndex = 0;
			// 
			// _hScrollBar
			// 
			this->_hScrollBar->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->_hScrollBar->Location = System::Drawing::Point(0, 0);
			this->_hScrollBar->Name = "_hScrollBar";
			this->_hScrollBar->Size = System::Drawing::Size(408, 16);
			this->_hScrollBar->TabIndex = 0;
			this->_hScrollBar->Scroll += gcnew System::Windows::Forms::ScrollEventHandler(this, &LayoutControl::hScrollBar_Scroll);
			// 
			// _vScrollBar
			// 
			this->_vScrollBar->Dock = System::Windows::Forms::DockStyle::Right;
			this->_vScrollBar->Location = System::Drawing::Point(408, 0);
			this->_vScrollBar->Name = "_vScrollBar";
			this->_vScrollBar->Size = System::Drawing::Size(16, 394);
			this->_vScrollBar->TabIndex = 1;
			this->_vScrollBar->Scroll += gcnew System::Windows::Forms::ScrollEventHandler(this, &LayoutControl::vScrollBar_Scroll);
			// 
			// _contextMenuRight
			// 
			this->_contextMenuRight->MenuItems->AddRange(gcnew array<System::Windows::Forms::MenuItem^>(10) {this->_cMnuMoveUp, this->_cMnuMoveDown, this->_menuItem2, this->_cMnuSelAli, this->_cMnuMarAli, this->_menuItem19, this->_cMnuSelFit, this->_cMnuMarFit, this->_menuItem4, this->_cMnuDelete});
			// 
			// _cMnuMoveUp
			// 
			this->_cMnuMoveUp->Index = 0;
			this->_cMnuMoveUp->Text = TopoGraphicxGIS::MessageStrings::LayoutMenuStripSelectMoveUp;
			this->_cMnuMoveUp->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMoveUp_Click);
			// 
			// _cMnuMoveDown
			// 
			this->_cMnuMoveDown->Index = 1;
			this->_cMnuMoveDown->Text = TopoGraphicxGIS::MessageStrings::LayoutMenuStripSelectMoveDown;
			this->_cMnuMoveDown->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMoveDown_Click);
			// 
			// _menuItem2
			// 
			this->_menuItem2->Index = 2;
			this->_menuItem2->Text = "-";
			// 
			// _cMnuSelAli
			// 
			this->_cMnuSelAli->Index = 3;
			this->_cMnuSelAli->MenuItems->AddRange(gcnew array<System::Windows::Forms::MenuItem^>(6) {this->_cMnuSelLeft, this->_cMnuSelRight, this->_cMnuSelTop, this->_cMnuSelBottom, this->_cMnuSelHor, this->_cMnuSelVert});
			this->_cMnuSelAli->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuSelectionAlignment;
			// 
			// _cMnuSelLeft
			// 
			this->_cMnuSelLeft->Index = 0;
			this->_cMnuSelLeft->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuLeft;
			this->_cMnuSelLeft->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelLeft_Click);
			// 
			// _cMnuSelRight
			// 
			this->_cMnuSelRight->Index = 1;
			this->_cMnuSelRight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuRight;
			this->_cMnuSelRight->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelRight_Click);
			// 
			// _cMnuSelTop
			// 
			this->_cMnuSelTop->Index = 2;
			this->_cMnuSelTop->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuTop;
			this->_cMnuSelTop->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelTop_Click);
			// 
			// _cMnuSelBottom
			// 
			this->_cMnuSelBottom->Index = 3;
			this->_cMnuSelBottom->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuBottom;
			this->_cMnuSelBottom->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelBottom_Click);
			// 
			// _cMnuSelHor
			// 
			this->_cMnuSelHor->Index = 4;
			this->_cMnuSelHor->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHor;
			this->_cMnuSelHor->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelHor_Click);
			// 
			// _cMnuSelVert
			// 
			this->_cMnuSelVert->Index = 5;
			this->_cMnuSelVert->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuVert;
			this->_cMnuSelVert->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelVert_Click);
			// 
			// _cMnuMarAli
			// 
			this->_cMnuMarAli->Index = 4;
			this->_cMnuMarAli->MenuItems->AddRange(gcnew array<System::Windows::Forms::MenuItem^>(6) {this->_cMnuMargLeft, this->_cMnuMargRight, this->_cMnuMargTop, this->_cMnuMargBottom, this->_cMnuMargHor, this->_cMnuMargVert});
			this->_cMnuMarAli->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuMargAlign;
			// 
			// _cMnuMargLeft
			// 
			this->_cMnuMargLeft->Index = 0;
			this->_cMnuMargLeft->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuLeft;
			this->_cMnuMargLeft->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargLeft_Click);
			// 
			// _cMnuMargRight
			// 
			this->_cMnuMargRight->Index = 1;
			this->_cMnuMargRight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuRight;
			this->_cMnuMargRight->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargRight_Click);
			// 
			// _cMnuMargTop
			// 
			this->_cMnuMargTop->Index = 2;
			this->_cMnuMargTop->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuTop;
			this->_cMnuMargTop->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargTop_Click);
			// 
			// _cMnuMargBottom
			// 
			this->_cMnuMargBottom->Index = 3;
			this->_cMnuMargBottom->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuBottom;
			this->_cMnuMargBottom->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargBottom_Click);
			// 
			// _cMnuMargHor
			// 
			this->_cMnuMargHor->Index = 4;
			this->_cMnuMargHor->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHor;
			this->_cMnuMargHor->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargHor_Click);
			// 
			// _cMnuMargVert
			// 
			this->_cMnuMargVert->Index = 5;
			this->_cMnuMargVert->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuVert;
			this->_cMnuMargVert->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargVert_Click);
			// 
			// _menuItem19
			// 
			this->_menuItem19->Index = 5;
			this->_menuItem19->Text = "-";
			// 
			// _cMnuSelFit
			// 
			this->_cMnuSelFit->Index = 6;
			this->_cMnuSelFit->MenuItems->AddRange(gcnew array<System::Windows::Forms::MenuItem^>(2) {this->_cMnuSelWidth, this->_cMnuSelHeight});
			this->_cMnuSelFit->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuSelectionFit;
			// 
			// _cMnuSelWidth
			// 
			this->_cMnuSelWidth->Index = 0;
			this->_cMnuSelWidth->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuWidth;
			this->_cMnuSelWidth->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelWidth_Click);
			// 
			// _cMnuSelHeight
			// 
			this->_cMnuSelHeight->Index = 1;
			this->_cMnuSelHeight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHeight;
			this->_cMnuSelHeight->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuSelHeight_Click);
			// 
			// _cMnuMarFit
			// 
			this->_cMnuMarFit->Index = 7;
			this->_cMnuMarFit->MenuItems->AddRange(gcnew array<System::Windows::Forms::MenuItem^>(2) {this->_cMnuMargWidth, this->_cMnuMargHeight});
			this->_cMnuMarFit->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuMarginFit;
			// 
			// _cMnuMargWidth
			// 
			this->_cMnuMargWidth->Index = 0;
			this->_cMnuMargWidth->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuWidth;
			this->_cMnuMargWidth->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargWidth_Click);
			// 
			// _cMnuMargHeight
			// 
			this->_cMnuMargHeight->Index = 1;
			this->_cMnuMargHeight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHeight;
			this->_cMnuMargHeight->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuMargHeight_Click);
			// 
			// _menuItem4
			// 
			this->_menuItem4->Index = 8;
			this->_menuItem4->Text = "-";
			// 
			// _cMnuDelete
			// 
			this->_cMnuDelete->Index = 9;
			this->_cMnuDelete->Text = TopoGraphicxGIS::MessageStrings::LayoutMenuStripSelectDelete;
			this->_cMnuDelete->Click += gcnew System::EventHandler(this, &LayoutControl::cMnuDelete_Click);
			// 
			// LayoutControl
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->_vScrollBar);
			this->Controls->Add(this->_hScrollBarPanel);
			this->Name = "LayoutControl";
			this->Size = System::Drawing::Size(424, 410);
			this->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &LayoutControl::LayoutControl_MouseMove);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &LayoutControl::LayoutControl_KeyUp);
			this->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &LayoutControl::LayoutControl_MouseDown);
			this->Resize += gcnew System::EventHandler(this, &LayoutControl::LayoutControl_Resize);
			this->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &LayoutControl::LayoutControl_MouseUp);
			this->_hScrollBarPanel->ResumeLayout(false);
			this->ResumeLayout(false);

		}
	}
}
