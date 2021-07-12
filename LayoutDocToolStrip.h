#pragma once
//********************************************************************************************************
// Product Name: MapWindow.Layout.LayoutDocToolStrip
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
//********************************************************************************************************


using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	/// <summary>
	/// A Brian Marchioni original toolstrip... preloaded with content.
	/// </summary>
	public ref class LayoutDocToolStrip : ToolStrip
{
	#pragma region "Private Variables"

	private: PrintLayOutControl^ _layoutControl;
	private: ToolStripButton^ _btnNew;
	private: ToolStripButton^ _btnOpen;
	private: ToolStripButton^ _btnSave;
	private: ToolStripButton^ _btnSaveAs;
	private: ToolStripButton^ _btnPrint;

	#pragma endregion

	#pragma region Constructor

		/// <summary>
		/// Creates an instance of the toolstrip
		/// </summary>
public:
	LayoutDocToolStrip(void)
	{
		InitializeComponent();
	}

protected:
	/// <summary>
	/// Clean up any resources being used.
	/// </summary>
	~LayoutDocToolStrip()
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
		}
	}

#pragma endregion
private:
	/// <summary>
	/// Required designer variable.
	/// </summary>
	System::ComponentModel::Container ^components;

private: 
	void InitializeComponent()
	{
		System::ComponentModel::ComponentResourceManager^ resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip::typeid);
		this->_btnNew = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnOpen = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnSave = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnSaveAs = gcnew System::Windows::Forms::ToolStripButton();
		this->_btnPrint = gcnew System::Windows::Forms::ToolStripButton();
		this->SuspendLayout();
		// 
		// _btnZoomIn
		// 
		this->_btnNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnNew->Image = Images::file_new;
		this->_btnNew->Size = System::Drawing::Size(23, 22);
		this->_btnNew->Text = MessageStrings::LayoutMenuStripNew;
		this->_btnNew->Click += gcnew System::EventHandler(this->_btnNew_Click);
		// 
		// _btnZoomOut
		// 
		this->_btnOpen->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnOpen->Image = Images::FolderOpen;
		this->_btnOpen->Size = System::Drawing::Size(23, 22);
		this->_btnOpen->Text = MessageStrings::LayoutMenuStripOpen;
		this->_btnOpen->Click += gcnew System::EventHandler(this->_btnOpen_Click);
		// 
		// _btnZoomFullExtent
		// 
		this->_btnSave->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnSave->Image = Images::save::ToBitmap();
		this->_btnSave->Size = System::Drawing::Size(23, 22);
		this->_btnSave->Text = MessageStrings::LayoutMenuStripSave;
		this->_btnSave->Click += gcnew System::EventHandler(this->_btnSave_Click);
		// 
		// _comboZoom
		// 
		this->_btnSaveAs->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnSaveAs->Image = Images::file_saveas;
		this->_btnSaveAs->Size = System::Drawing::Size(23, 22);
		this->_btnSaveAs->Text = MessageStrings::LayoutMenuStripSaveAs;
		this->_btnSaveAs->Click += gcnew EventHandler(_btnSaveAs_Click);

		this->_btnPrint->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
		this->_btnPrint->Image = Images::printer;
		this->_btnPrint->Size = System::Drawing::Size(23, 22);
		this->_btnPrint->Text = MessageStrings::LayoutMenuStripPrint;
		this->_btnPrint->Click += gcnew EventHandler(_btnPrint_Click);

		// 
		// LayoutToolStrip
		// 
		this->Items->AddRange(System::Windows::Forms::ToolStripItem[]{
			this->_btnnew,
			this->_btnOpen,
			this->_btnSave,
			this->_btnSaveAs,
			gcnew ToolStripSeparator(),
			this->_btnPrint });
		this->ResumeLayout(false);

	}


	#pragma region Envent Handlers

		//Fires the print method on the layoutcontrol
	void _btnPrint_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl::Print();
	}

	//Fires the saveas method on the layoutcontrol
	void _btnSaveAs_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl::SaveLayout(true);
	}

	//Fires the save method on the layoutcontrol
	void _btnSave_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl::SaveLayout(false);
	}

	//Fires the new method on the layoutcontrol
	void _btnNew_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl::NewLayout(true);
	}

	//Fires the open method on the layoutcontrol
	void _btnOpen_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl::LoadLayout(true);
	}

	#pragma endregion
}
}

