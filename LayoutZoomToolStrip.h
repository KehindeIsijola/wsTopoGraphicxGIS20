//********************************************************************************************************
// Product Name: MapWindow.Layout.LayoutToolStrip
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
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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
public ref class LayoutZoomToolStrip : ToolStrip
{
	#pragma region private Variables

	private: PrintLayOutControl^ _layoutControl;
	private: ToolStripButton^ _btnZoomIn;
	private: ToolStripButton^ _btnZoomOut;
	private: ToolStripButton^ _btnZoomFullExtent;
	private: ToolStripComboBox^ _comboZoom;

	#pragma endregion

	#pragma region Constructor

		/// <summary>
		/// Creates an instance of the toolstrip
		/// </summary>
public:
	LayoutZoomToolStrip()
	{
		InitializeComponent();
	}
protected:
	/// <summary>
	/// Clean up any resources being used.
	/// </summary>
	~LayoutZoomToolStrip()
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
	property PrintLayOutControl^ LayoutControl
	{
		PrintLayOutControl^ get(){ return _layoutControl; }
		void set(PrintLayOutControl^ value)
		{
			_layoutControl = value;
		if (_layoutControl == nullptr) return;
		_layoutControl->ZoomChanged += gcnew EventHandler(_layoutControl_ZoomChanged);
		_layoutControl_ZoomChanged(nullptr, nullptr);
		}
	}

		#pragma endregion
	
private:
	/// <summary>
	/// Required designer variable.
	/// </summary>
	System::ComponentModel::Container ^components;

	private: void InitializeComponent()
	{
		System::ComponentModel::ComponentResourceManager resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip:typeid);
		this->_btnZoomIn = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnZoomOut = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnZoomFullExtent = gcnew System::Windows::Forms::ToolStripButton();
		this->_comboZoom = gcnew System::Windows::Forms::ToolStripComboBox();
		this->SuspendLayout();
		// 
		// _btnZoomIn
		// 
		this->_btnZoomIn->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnZoomIn->Image = Images::layout_zoom_In::ToBitmap();
		this->_btnZoomIn->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->_btnZoomIn->Name = "_btnZoomIn";
		this->_btnZoomIn->Size = System::Drawing::Size(23, 22);
		this->_btnZoomIn->Text = global::MapWindow::MessageStrings::LayoutToolStripZoomIn;
		this->_btnZoomIn->Click += gcnew System::EventHandler(this->_btnZoomIn_Click);
		// 
		// _btnZoomOut
		// 
		this->_btnZoomOut->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnZoomOut->Image = Images::layout_zoom_Out::ToBitmap();
		this->_btnZoomOut->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->_btnZoomOut->Name = "_btnZoomOut";
		this->_btnZoomOut->Size = System::Drawing::Size(23, 22);
		this->_btnZoomOut->Text = global::MapWindow::MessageStrings::LayoutToolStripZoomOut;
		this->_btnZoomOut->Click += gcnew System::EventHandler(this->_btnZoomOut_Click);
		// 
		// _btnZoomFullExtent
		// 
		this->_btnZoomFullExtent->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnZoomFullExtent->Image = Images::layout_zoom_full_extent::ToBitmap();
		this->_btnZoomFullExtent->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->_btnZoomFullExtent->Name = "_btnZoomFullExtent";
		this->_btnZoomFullExtent->Size = System::Drawing::Size(23, 22);
		this->_btnZoomFullExtent->Text = global::MapWindow::MessageStrings::LayoutToolStripZoomFull;
		this->_btnZoomFullExtent->Click += gcnew System::EventHandler(this->_btnZoomFullExtent_Click);
		// 
		// _comboZoom
		// 
		this->_comboZoom->Items->AddRange(gcnew Object[]{
			"50%",
			"75%",
			"100%",
			"150%",
			"200%",
			"300%" });
		this->_comboZoom->Name = "_comboZoom";
		this->_comboZoom->Size = System::Drawing::Size(75, 21);
		this->_comboZoom->SelectedIndexChanged += gcnew System::EventHandler(this->_comboZoom_SelectedIndexChanged);
		this->_comboZoom->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this->_comboZoom_KeyPress);
		// 
		// LayoutToolStrip
		// 
		this->Items->AddRange(gcnew System::Windows::Forms::ToolStripItem[]{
			this->_btnZoomIn,
			this->_btnZoomOut,
			this->_btnZoomFullExtent,
			this->_comboZoom });
		this->ResumeLayout(false);

	}

	#pragma region Envent Handlers

	void _comboZoom_SelectedIndexChanged(Object^ sender, EventArgs^ e)
	{
		String input = _comboZoom->Text->Replace("%", "");
		_layoutControl->Zoom = Convert::ToInt32(input) / 100f;
	}

	void _comboZoom_KeyPress(Object^ sender, KeyPressEventArgs^ e)
	{
		if (e->KeyChar == (char)Keys::Enter)
		{
			try
			{
				String input = _comboZoom->Text->Replace("%","");
				float newZoom = Convert::ToInt32(input) / 100;
				_layoutControl->Zoom = newZoom;
			}
			catch
			{
				_comboZoom->Text = (_layoutControl->Zoom * 100)->ToString() + "%";
			}
		}
	}

	void _layoutControl_ZoomChanged(Object^ sender, EventArgs^ e)
	{
		_comboZoom->Text = String::Format("{0:0}", _layoutControl->Zoom * 100) + "%";
	}

	//Fires when the user clicks the zoom to full extent button
	void _btnZoomFullExtent_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ZoomFitToScreen();
	}

	//Fires the zoom in control on the modeler
	void _btnZoomIn_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ZoomIn();
	}

	//Fires the zoom out control on the modeler
	void _btnZoomOut_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ZoomOut();
	}

	#pragma endregion
}
}

