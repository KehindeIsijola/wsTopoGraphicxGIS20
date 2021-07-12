#pragma once
//********************************************************************************************************
// Product Name: MapWindow.Layout.LayoutInsertToolStrip
// Description:  A tool strip designed to work along with the layout engine
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Aug, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//************************************************+********************************************************


using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS {
	/// <summary>
	/// A Brian Marchioni original toolstrip... preloaded with content.
	/// </summary>
	public ref class LayoutInsertToolStrip : public ToolStrip
{
	#pragma region Private Variables

	private: PrintLayOutControl^ _layoutControl;
	private: ToolStripButton^ _btnMap;
	private: ToolStripButton^ _btnText;
	private: ToolStripButton^ _btnRectangle;
	private: ToolStripButton^ _btnNorthArrow;
	private: ToolStripButton^ _btnBitmap;
	private: ToolStripButton^ _btnScaleBar;
	private: ToolStripButton^ _btnLegend;
			 // Required designer variable.
private: System::ComponentModel::IContainer^ components = nullptr;

	#pragma endregion

	#pragma region Constructor

		/// <summary>
		/// Creates an instance of the toolstrip
		/// </summary>
public:
	LayoutInsertToolStrip(void)
	{
		InitializeComponent();
	}
protected:
	/// <summary>
	/// Clean up any resources being used.
	/// </summary>
	~LayoutInsertToolStrip()
	{
		if (components)
		{
			delete components;
		}
	}

	#pragma endregion

	#pragma region properties

		/// <summary>
		/// The layout control associated with this toolstrip
		/// </summary>
public:	
	[Browsable(false)]
	PrintLayOutControl^ LayoutControl
	{
		get{ return _layoutControl; }
	set{ _layoutControl = value; 
	if (_layoutControl == nullptr) return; }
	}

		#pragma endregion

	System::ComponentModel::ComponentResourceManager resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip::typeid);
	
	void InitializeComponent()
		{
		this->_btnMap = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnText = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnRectangle = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnNorthArrow = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnBitmap = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnScaleBar = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnLegend = gcnew System::Windows::Forms::ToolStripButton();
		this->SuspendLayout();
		// 
		// _btnMap
		// 
		this->_btnMap->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnMap->Image = Images::map;
		this->_btnMap->Size = gcnew System::Drawing::Size(23, 22);
		this->_btnMap->Text = MessageStrings::LayoutInsertToolStripMap;
		this->_btnMap->Click += gcnew System::EventHandler(this->btnMap_Click);
		// 
		// _btnText
		// 
		this->_btnText->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnText->Image = Images::text;
		this->_btnText->Size = gcnew System::Drawing::Size(23, 22);
		this->_btnText->Text = MessageStrings::LayoutInsertToolStripText;
		this->_btnText->Click += gcnew System::EventHandler(this->btnText_Click);
		// 
		// _btnRectangle
		// 
		this->_btnRectangle->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnRectangle->Image = Images::Rectangle;
		this->_btnRectangle->Size = System::Drawing::Size(23, 22);
		this->_btnRectangle->Text = MessageStrings::LayoutInsertToolStripRectangle;
		this->_btnRectangle->Click += gcnew System::EventHandler(this->btnRectangle_Click);
		// 
		// _comboNorthArrow
		// 
		this->_btnNorthArrow->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnNorthArrow->Image = Images::NorthArrow;
		this->_btnNorthArrow->Size = System::Drawing::Size(23, 22);
		this->_btnNorthArrow->Text = MessageStrings::LayoutInsertToolStripNorthArrow;
		this->_btnNorthArrow->Click += gcnew EventHandler(_btnNorthArrow_Click);

		//_Insert Scale bar
		this->_btnScaleBar->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnScaleBar->Image = Images::ScaleBar;
		this->_btnScaleBar->Size = System::Drawing::Size(23, 22);
		this->_btnScaleBar->Text = MessageStrings::LayoutInsertMenuStripScaleBar;
		this->_btnScaleBar->Click += gcnew EventHandler(_btnScaleBar_Click);

		//_Insert Legend
		this->_btnLegend->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnLegend->Image = Images::Legend;
		this->_btnLegend->Size = System::Drawing::Size(23, 22);
		this->_btnLegend->Text = MessageStrings::LayoutInsertMenuStripLegend;
		this->_btnLegend->Click += gcnew EventHandler(_btnLegend_Click);

		//_Insert Bitmap
		this->_btnBitmap->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnBitmap->Image = Images::Apple;
		this->_btnBitmap->Size = System::Drawing::Size(23, 22);
		this->_btnBitmap->Text = MessageStrings::LayoutInsertToolStripBitmap;
		this->_btnBitmap->Click += gcnew EventHandler(_btnBitmap_Click);

		// 
		// LayoutToolStrip
		// 
		this->Items->AddRange(gcnew System::Windows::Forms::ToolStripItem[]{
			this->_btnMap,
			this->_btnNorthArrow,
			this->_btnLegend,
			this->_btnScaleBar,
			this->_btnText,
			this->_btnRectangle,
			this->_btnBitmap });
		this->ResumeLayout(false);

	}

	#pragma region "Envent Handlers"

	void _btnLegend_Click(Object^ sender, EventArgs^ e)
	{
		LayoutLegend^ lsb = _layoutControl->CreateLegendElement() as LayoutLegend;
		List<LayoutElement> mapElements = _layoutControl->LayoutElements->FindAll(delegate(LayoutElement^ o) { return (o is LayoutMap); });
		if (mapElements.Count > 0)
			lsb->Map = mapElements[0] as LayoutMap;
		lsb->LayoutControl = _layoutControl;
		_layoutControl->AddElementWithMouse(lsb);
	}

	//Adds a scale bar element to the layout and if there is already a map on the form we link it to the first one
	void _btnScaleBar_Click(Object^ sender, EventArgs^ e)
	{
		LayoutScaleBar^ lsb = _layoutControl->CreateScaleBarElement() as LayoutScaleBar;
		List<LayoutElement^> mapElements = _layoutControl->LayoutElements->FindAll(delegate(LayoutElement o) { return (o is LayoutMap); });
		if (mapElements->Count > 0)
			lsb->Map = mapElements[0] as LayoutMap;
		lsb->LayoutControl = _layoutControl;
		_layoutControl->AddElementWithMouse(lsb);
	}

	//Fires the print method on the layoutcontrol
	void _btnMap_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->AddElementWithMouse(_layoutControl->CreateMapElement());
	}

	//Fires the saveas method on the layoutcontrol
	void _btnText_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->AddElementWithMouse(gcnew LayoutText());
	}

	//Fires the save method on the layoutcontrol
	void _btnRectangle_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->AddElementWithMouse(gcnew LayoutRectangle());
	}

	//Fires the new method on the layoutcontrol
	void _btnNorthArrow_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->AddElementWithMouse(gcnew LayoutNorthArrow());
	}

	//Fires the open method on the layoutcontrol
	void _btnBitmap_Click(Object^ sender, EventArgs^ e)
	{
		OpenFileDialog^ ofd = gcnew OpenFileDialog();
		ofd->Filter = "Images (*.png, *.jpg, *.bmp, *.gif, *.tif)|*.png;*.jpg;*.bmp;*.gif;*.tif";
		ofd->FilterIndex = 1;
		ofd->CheckFileExists = true;
		if (ofd->ShowDialog() == DialogResult::OK)
		{
			LayoutBitmap^ newBitmap = gcnew LayoutBitmap();
			newBitmap->Size = System::Drawing::SizeF(100, 100);
			newBitmap->Filename = ofd->FileName;
			_layoutControl->AddElementWithMouse(newBitmap);
		}
	}

	#pragma endregion
	}
}

