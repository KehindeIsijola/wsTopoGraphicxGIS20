#include "ColorBreakViewer.h"
#include "ThreeColumnHeaderPanel.h"
#include "TopoGraphicxGIS.Components.ColorBreakPanel.h"
#include "../ColorPanelStyle.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void ColorBreakViewer::InitializeComponent()
		{
			this->scrContentScrollBar = gcnew System::Windows::Forms::VScrollBar();
			this->pnlHeader = gcnew TopoGraphicxGIS::Components::ThreeColumnHeaderPanel();
			this->pnlColors = gcnew TopoGraphicxGIS::Components::ColorBreakPanel();
			this->pnlValues = gcnew TopoGraphicxGIS::Components::ColorBreakPanel();
			this->pnlCaptions = gcnew TopoGraphicxGIS::Components::ColorBreakPanel();
			this->pnlContent = gcnew System::Windows::Forms::Panel();
			this->divContentSplitter = gcnew System::Windows::Forms::Splitter();
			this->pnlContent->SuspendLayout();
			this->SuspendLayout();
			// 
			// scrContentScrollBar
			// 
			this->scrContentScrollBar->Dock = System::Windows::Forms::DockStyle::Right;
			this->scrContentScrollBar->Location = gcnew System::Drawing::Point(337, 0);
			this->scrContentScrollBar->Name = "scrContentScrollBar";
			this->scrContentScrollBar->Size = gcnew System::Drawing::Size(18, 423);
			this->scrContentScrollBar->TabIndex = 12;
			// 
			// pnlHeader
			// 
			this->pnlHeader->AutoSizeHeight = true;
			this->pnlHeader->AutoSizeLeftColumn = false;
			this->pnlHeader->BorderVisible = true;
			this->pnlHeader->CellPadding = 2;
			this->pnlHeader->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlHeader->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->pnlHeader->LeftColumnText = "Colors";
			this->pnlHeader->LeftColumnWidth = 61;
			this->pnlHeader->Location = gcnew System::Drawing::Point(0, 0);
			this->pnlHeader->MiddleColumnText = "Values";
			this->pnlHeader->MiddleColumnWidth = 178;
			this->pnlHeader->Name = "pnlHeader";
			this->pnlHeader->PaddingColor = System::Drawing::SystemColors::ButtonFace;
			this->pnlHeader->RightColumnText = "Captions";
			this->pnlHeader->RightColumnWidth = 178;
			this->pnlHeader->Size = gcnew System::Drawing::Size(418, 28);
			this->pnlHeader->TabIndex = 7;
			this->pnlHeader->TextAlignment = System::Windows::Forms::HorizontalAlignment::Center;
			// 
			// pnlColors
			// 
			this->pnlColors->ContentStyle = TopoGraphicxGIS::Components::ColorPanelStyle::Colors;
			this->pnlColors->Dock = System::Windows::Forms::DockStyle::Left;
			this->pnlColors->ErrorColor = System::Drawing::Color::Salmon;
			this->pnlColors->HasErrors = false;
			this->pnlColors->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->pnlColors->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->pnlColors->HorizontalAlignment = System::Windows::Forms::HorizontalAlignment::Left;
			this->pnlColors->ItemSpacing = 2;
			this->pnlColors->Location = gcnew System::Drawing::Point(0, 28);
			this->pnlColors->Name = "pnlColors";
			this->pnlColors->Size = gcnew System::Drawing::Size(63, 423);
			this->pnlColors->StartIndex = 0;
			this->pnlColors->TabIndex = 13;
			// 
			// pnlValues
			// 
			this->pnlValues->BackColor = System::Drawing::SystemColors::ControlLightLight;
			this->pnlValues->ContentStyle = TopoGraphicxGIS::Components::ColorPanelStyle::Colors;
			this->pnlValues->Dock = System::Windows::Forms::DockStyle::Left;
			this->pnlValues->ErrorColor = System::Drawing::Color::Salmon;
			this->pnlValues->HasErrors = false;
			this->pnlValues->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->pnlValues->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->pnlValues->HorizontalAlignment = System::Windows::Forms::HorizontalAlignment::Left;
			this->pnlValues->ItemSpacing = 2;
			this->pnlValues->Location = gcnew System::Drawing::Point(0, 0);
			this->pnlValues->Name = "pnlValues";
			this->pnlValues->Size = gcnew System::Drawing::Size(173, 423);
			this->pnlValues->StartIndex = 0;
			this->pnlValues->TabIndex = 14;
			this->pnlValues->StatusUpdated += gcnew System::EventHandler(this, &ColorBreakViewer::pnlValues_StatusUpdated);
			// 
			// pnlCaptions
			// 
			this->pnlCaptions->BackColor = System::Drawing::SystemColors::ControlLightLight;
			this->pnlCaptions->ContentStyle = TopoGraphicxGIS::Components::ColorPanelStyle::Colors;
			this->pnlCaptions->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlCaptions->ErrorColor = System::Drawing::Color::Salmon;
			this->pnlCaptions->HasErrors = false;
			this->pnlCaptions->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->pnlCaptions->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->pnlCaptions->HorizontalAlignment = System::Windows::Forms::HorizontalAlignment::Left;
			this->pnlCaptions->ItemSpacing = 2;
			this->pnlCaptions->Location = gcnew System::Drawing::Point(173, 0);
			this->pnlCaptions->Name = "pnlCaptions";
			this->pnlCaptions->Size = gcnew System::Drawing::Size(182, 423);
			this->pnlCaptions->StartIndex = 0;
			this->pnlCaptions->TabIndex = 15;
			// 
			// pnlContent
			// 
			this->pnlContent->Controls->Add(this->divContentSplitter);
			this->pnlContent->Controls->Add(this->scrContentScrollBar);
			this->pnlContent->Controls->Add(this->pnlCaptions);
			this->pnlContent->Controls->Add(this->pnlValues);
			this->pnlContent->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlContent->Location = gcnew System::Drawing::Point(63, 28);
			this->pnlContent->Name = "pnlContent";
			this->pnlContent->Size = gcnew System::Drawing::Size(355, 423);
			this->pnlContent->TabIndex = 16;
			// 
			// divContentSplitter
			// 
			this->divContentSplitter->Location = gcnew System::Drawing::Point(173, 0);
			this->divContentSplitter->Name = "divContentSplitter";
			this->divContentSplitter->Size = gcnew System::Drawing::Size(4, 423);
			this->divContentSplitter->TabIndex = 16;
			this->divContentSplitter->TabStop = false;
			// 
			// ColorBreakViewer
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->pnlContent);
			this->Controls->Add(this->pnlColors);
			this->Controls->Add(this->pnlHeader);
			this->Name = "ColorBreakViewer";
			this->Size = gcnew System::Drawing::Size(418, 451);
			this->pnlContent->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		ColorBreakViewer::ColorBreakViewer()
		{
			InitializeComponent();

			_colorBreaks = gcnew List<IColorCategory^>();
			UserControl::AutoScaleMode = AutoScaleMode::None;
			pnlColors->ContentStyle = ColorPanelStyle::Colors;
			// The only one that needs to worry about validation is this one
			pnlValues->ContentStyle = ColorPanelStyle::Values;
			pnlCaptions->ContentStyle = ColorPanelStyle::Captions;
			System::Diagnostics::Debug::WriteLine("ColorBreakViewerConstructor");
			scrContentScrollBar->Visible = false; // initially this is not visible.
			pnlValues->Width += scrContentScrollBar->Width / 2; // in the designer it is visible so adjust these
			pnlCaptions->Width += scrContentScrollBar->Width / 2;
			ResetHeader();
		}

		void ColorBreakViewer::ColorBreakViewer_KeyPress(Object ^sender, KeyPressEventArgs ^e)
		{
			MessageBox::Show("Delete!");
		}

		void ColorBreakViewer::OnLoad(EventArgs ^e)
		{
			System::Diagnostics::Debug::WriteLine("ColorBreakViewer-OnLoad");
			UserControl::OnLoad(e);

			this->Click += gcnew EventHandler(this, &ColorBreakViewer::ColorBreakViewer_Click);
			this->Resize += gcnew EventHandler(this, &ColorBreakViewer::ColorSchemeViewer_Resize);

			// Scroll
			scrContentScrollBar->Scroll += gcnew ScrollEventHandler(this, &ColorBreakViewer::scrContentScrollBar_Scroll);

			// Resize
			pnlColors->Resize += gcnew EventHandler(this, &ColorBreakViewer::pnlColors_Resize);
			pnlValues->Resize += gcnew EventHandler(this, &ColorBreakViewer::pnlValues_Resize);
			pnlCaptions->Resize += gcnew EventHandler(this, &ColorBreakViewer::pnlCaptions_Resize);

			// Validation
			pnlCaptions->EditBoxHidden += gcnew System::EventHandler(this, &ColorBreakViewer::pnlCaptions_EditBoxHidden);
			pnlValues->EditBoxHidden += gcnew System::EventHandler(this, &ColorBreakViewer::pnlValues_EditBoxHidden);
			pnlColors->EditBoxHidden += gcnew System::EventHandler(this, &ColorBreakViewer::pnlColors_EditBoxHidden);

			// Refresh
			pnlCaptions->Refreshed += gcnew System::EventHandler(this, &ColorBreakViewer::pnlCaptions_Refreshed);
			pnlValues->Refreshed += gcnew System::EventHandler(this, &ColorBreakViewer::pnlValues_Refreshed);
			pnlColors->Refreshed += gcnew System::EventHandler(this, &ColorBreakViewer::pnlColors_Refreshed);

			this->KeyPress += gcnew KeyPressEventHandler(this, &ColorBreakViewer::ColorBreakViewer_KeyPress);
		}

		void ColorBreakViewer::OnInvalidated(InvalidateEventArgs ^e)
		{
			UserControl::OnInvalidated(e);
			pnlCaptions->Invalidate();
			pnlColors->Invalidate();
			pnlHeader->Invalidate();
			pnlValues->Invalidate();
		}

		void ColorBreakViewer::ClearSelection()
		{
			pnlColors->ClearSelection();
			pnlValues->ClearSelection();
			pnlCaptions->ClearSelection();
		}

		IColorCategory ^ColorBreakViewer::GetItemAt(int y)
		{
			int indx = GetIndexAt(y);
			if (indx == -1)
			{
				return nullptr;
			}
			return _colorBreaks[indx];
		}

		int ColorBreakViewer::GetIndexAt(int y)
		{
			if (y < pnlHeader->Height)
			{
				return -1;
			}
			int index = scrContentScrollBar->Value + Convert::ToInt32(Math::Floor(safe_cast<double>(y - pnlHeader->Height) / _itemHeight));
			if (index > _colorBreaks->Count)
			{
				return -1;
			}
			return index;
		}

		void ColorBreakViewer::IntializeControl(IList<IColorCategory^> ^colorBreaks)
		{
			_colorBreaks = colorBreaks;
			pnlValues->ColorBreaks = colorBreaks;
			pnlColors->ColorBreaks = colorBreaks;
			pnlCaptions->ColorBreaks = colorBreaks;
		}

		IList<IColorCategory^> ^ColorBreakViewer::ColorBreaks::get()
		{
			return _colorBreaks;
		}

		void ColorBreakViewer::ColorBreaks::set(IList<IColorCategory^> ^value)
		{
			_colorBreaks = value;
			pnlValues->ColorBreaks = value;
			pnlColors->ColorBreaks = value;
			pnlCaptions->ColorBreaks = value;
		}

		ColorBreakPanel ^ColorBreakViewer::ColorPanel::get()
		{
			return pnlColors;
		}

		void ColorBreakViewer::ColorPanel::set(ColorBreakPanel ^value)
		{
			pnlColors = value;
		}

		Font ^ColorBreakViewer::Font::get()
		{
			return UserControl::Font;
		}

		void ColorBreakViewer::Font::set(Font ^value)
		{
			SizeF ^ruler = this->CreateGraphics().MeasureString("Test", value);
			_itemHeight = Convert::ToInt32(ruler->Height) + _itemSpacing;
			UserControl::Font = value;
			pnlValues->Font = value;
			pnlColors->Font = value;
			pnlCaptions->Font = value;
			this->Refresh();
		}

		Color ^ColorBreakViewer::HeaderBackgroundColor::get()
		{
			return pnlHeader->BackColor;
		}

		void ColorBreakViewer::HeaderBackgroundColor::set(Color ^value)
		{
			pnlHeader->BackColor = value;
			this->Refresh();
		}

		bool ColorBreakViewer::HeaderBorderVisible::get()
		{
			return pnlHeader->BorderVisible;
		}

		void ColorBreakViewer::HeaderBorderVisible::set(bool value)
		{
			pnlHeader->BorderVisible = value;
			this->Refresh();
		}

		Font ^ColorBreakViewer::HeaderFont::get()
		{
			return pnlHeader->Font;
		}

		void ColorBreakViewer::HeaderFont::set(Font ^value)
		{
			pnlHeader->Font = value;
			this->Refresh();
		}

		Color ^ColorBreakViewer::HeaderForeColor::get()
		{
			return pnlHeader->ForeColor;
		}

		void ColorBreakViewer::HeaderForeColor::set(Color ^value)
		{
			pnlHeader->ForeColor = value;
			this->Refresh();
		}

		System::Windows::Forms::HorizontalAlignment ^ColorBreakViewer::HeaderTextAlignment::get()
		{
			return pnlHeader->TextAlignment;
		}

		void ColorBreakViewer::HeaderTextAlignment::set(System::Windows::Forms::HorizontalAlignment ^value)
		{
			pnlHeader->TextAlignment = value;
		}

		int ColorBreakViewer::ItemSpacing::get()
		{
			return _itemSpacing;
		}

		void ColorBreakViewer::ItemSpacing::set(int value)
		{
			_itemSpacing = value;
			pnlCaptions->ItemSpacing = value;
			pnlColors->ItemSpacing = value;
			pnlValues->ItemSpacing = value;
			SizeF ^ruler = this->CreateGraphics().MeasureString("Test", Font);
			ItemHeight = Convert::ToInt32(ruler->Height) + _itemSpacing * 2;
			this->Refresh();
		}

		int ColorBreakViewer::ItemHeight::get()
		{
			return _itemHeight;
		}

		void ColorBreakViewer::ItemHeight::set(int value)
		{
			_itemHeight = value;
			pnlCaptions->ItemHeight = value;
			pnlColors->ItemHeight = value;
			pnlValues->ItemHeight = value;
		}

		bool ColorBreakViewer::HasErrors::get()
		{
			return pnlValues->HasErrors;
		}

		Color ^ColorBreakViewer::HighlightColor::get()
		{
			return _highlightColor;
		}

		void ColorBreakViewer::HighlightColor::set(Color ^value)
		{
			_highlightColor = value;
			// setting here sets the color for all of the content panels
			pnlColors->HighlightColor = _highlightColor;
			pnlValues->HighlightColor = _highlightColor;
			pnlCaptions->HighlightColor = _highlightColor;
			this->Refresh();
		}

		Color ^ColorBreakViewer::HighlightTextColor::get()
		{
			return _highlightTextColor;
		}

		void ColorBreakViewer::HighlightTextColor::set(Color ^value)
		{
			_highlightTextColor = value;
			pnlColors->HighlightTextColor = _highlightTextColor;
			pnlValues->HighlightTextColor = _highlightTextColor;
			pnlCaptions->HighlightTextColor = _highlightTextColor;
			this->Refresh();
		}

		bool ColorBreakViewer::IsEditing::get()
		{
			if (pnlValues->IsEditing || pnlCaptions->IsEditing)
			{
				return false;
			}
			return true;
		}

		LayerTypes ^ColorBreakViewer::LayerType::get()
		{
			return _layerType;
		}

		void ColorBreakViewer::LayerType::set(LayerTypes ^value)
		{
			_layerType = value;
			pnlValues->LayerType = _layerType;
			pnlCaptions->LayerType = _layerType;
			pnlColors->LayerType = _layerType;
		}

		int ColorBreakViewer::ScrollBarWidth::get()
		{
			return scrContentScrollBar->Width;
		}

		void ColorBreakViewer::ScrollBarWidth::set(int value)
		{
			scrContentScrollBar->Width = value;
		}

		ColorBreakPanel ^ColorBreakViewer::TextPanel::get()
		{
			return pnlCaptions;
		}

		void ColorBreakViewer::TextPanel::set(ColorBreakPanel ^value)
		{
			pnlCaptions = value;
		}

		HorizontalAlignment ^ColorBreakViewer::TextAlignment::get()
		{
			return _textAlignment;
		}

		void ColorBreakViewer::TextAlignment::set(HorizontalAlignment ^value)
		{
			_textAlignment = value;
		}

		ColorBreakPanel ^ColorBreakViewer::ValuePanel::get()
		{
			return pnlValues;
		}

		void ColorBreakViewer::ValuePanel::set(ColorBreakPanel ^value)
		{
			pnlValues = value;
		}

		void ColorBreakViewer::OnPaint(PaintEventArgs ^e)
		{
			// Not even sure this happens
			UpdateScrollBar();
		}

		void ColorBreakViewer::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ColorBreakViewer::OnDataChanged()
		{
			DataChanged(this, gcnew EventArgs());
		}

		void ColorBreakViewer::OnResize(EventArgs ^e)
		{
			UserControl::OnResize(e);
			pnlValues->Width = (this->Width - pnlColors->Width) / 2;
		}

		void ColorBreakViewer::OnStatusUpdate()
		{
			StatusUpdated(this, gcnew EventArgs());
		}

		void ColorBreakViewer::pnlValues_StatusUpdated(Object ^sender, EventArgs ^e)
		{
			OnStatusUpdate();
		}

		void ColorBreakViewer::pnlColors_Refreshed(Object ^sender, EventArgs ^e)
		{
			Refresh();
		}

		void ColorBreakViewer::pnlValues_Refreshed(Object ^sender, EventArgs ^e)
		{
			Refresh();
		}

		void ColorBreakViewer::pnlCaptions_Refreshed(Object ^sender, EventArgs ^e)
		{
			Refresh();
		}

		void ColorBreakViewer::pnlColors_Resize(Object ^sender, EventArgs ^e)
		{
			ResetHeader();

		}

		void ColorBreakViewer::pnlCaptions_Resize(Object ^sender, EventArgs ^e)
		{
			ResetHeader();
		}

		void ColorBreakViewer::pnlValues_Resize(Object ^sender, EventArgs ^e)
		{
			ResetHeader();
		}

		void ColorBreakViewer::ColorSchemeViewer_Resize(Object ^sender, EventArgs ^e)
		{
			pnlCaptions->EditBox->Visible = false;
			pnlColors->EditBox->Visible = false;
			ResetHeader();
			this->Refresh();
		}

		void ColorBreakViewer::pnlColors_EditBoxHidden(Object ^sender, EventArgs ^e)
		{
			if (pnlValues->EditBox->Focused == true)
			{
				pnlValues->HideEditBox();
			}
			if (pnlCaptions->EditBox->Focused == true)
			{
				pnlCaptions->HideEditBox();
			}
		}

		void ColorBreakViewer::pnlValues_EditBoxHidden(Object ^sender, EventArgs ^e)
		{
			if (pnlCaptions->EditBox->Focused == true)
			{
				pnlCaptions->HideEditBox();
			}
		}

		void ColorBreakViewer::pnlCaptions_EditBoxHidden(Object ^sender, EventArgs ^e)
		{
			if (pnlValues->EditBox->Focused == true)
			{
				pnlValues->HideEditBox();
			}
		}

		void ColorBreakViewer::ColorBreakViewer_Click(Object ^sender, EventArgs ^e)
		{
			if (pnlValues->EditBox->Focused == true)
			{
				pnlValues->HideEditBox();
			}
			if (pnlCaptions->EditBox->Focused == true)
			{
				pnlCaptions->HideEditBox();
			}
		}

		void ColorBreakViewer::scrContentScrollBar_Scroll(Object ^sender, ScrollEventArgs ^e)
		{
			pnlCaptions->StartIndex = scrContentScrollBar->Value;
			pnlCaptions->HideEditBox();
			pnlColors->StartIndex = scrContentScrollBar->Value;
			pnlValues->StartIndex = scrContentScrollBar->Value;
			pnlValues->HideEditBox();
			Refresh();
		}

		void ColorBreakViewer::ResetHeader()
		{
			pnlHeader->SuspendLayout();
			pnlHeader->LeftColumnWidth = pnlColors->Width;
			pnlHeader->MiddleColumnWidth = pnlValues->Width + divContentSplitter->Width / 2;
			pnlHeader->RightColumnWidth = pnlContent->Width - (pnlValues->Width + divContentSplitter->Width);
			pnlHeader->ResumeLayout();
			Refresh();
		}

		void ColorBreakViewer::UpdateScrollBar()
		{
			if (this->Visible == false)
			{
				return;
			}
			int numOnScreen = Convert::ToInt32(Math::Floor(safe_cast<double>(this->ClientRectangle->Height / _itemHeight)));

			if (_colorBreaks->Count > numOnScreen)
			{
				if (scrContentScrollBar->Visible == false)
				{
					scrContentScrollBar->Visible = true;
					pnlValues->Width -= scrContentScrollBar->Width / 2;
					pnlCaptions->Width -= scrContentScrollBar->Width / 2;
					ResetHeader();
				}
				scrContentScrollBar->Maximum = _colorBreaks->Count - 1;
				scrContentScrollBar->LargeChange = numOnScreen;
			}
			else
			{
				if (scrContentScrollBar->Visible == true)
				{
					scrContentScrollBar->Visible = false;
					pnlValues->Width += scrContentScrollBar->Width / 2;
					pnlCaptions->Width += scrContentScrollBar->Width / 2;
					ResetHeader();
				}
			}

		}

		void ColorBreakViewerDesigner::Initialize(System::ComponentModel::IComponent ^component)
		{
			System::Windows::Forms::Design::ControlDesigner::Initialize(component);
			ColorBreakViewer ^myControl = safe_cast<ColorBreakViewer^>(component);
			EnableDesignMode(myControl->ValuePanel, "ValuePanel");
			EnableDesignMode(myControl->ColorPanel, "ColorPanel");
			EnableDesignMode(myControl->TextPanel, "TextPanel");
			//EnableDesignMode(myControl.ContentSplitter, "ContentSplitter");
			// Don't enable Header Panel.  It is much easier to drag and drop
			// if you can grab the header and effectivley grab the whole control.
			// Just expose the relavent header panel properties as properties on the control.
		}
	}
}
