#pragma once
//********************************************************************************************************
// Product Name: MapWindow.Layout.LayoutMenyStrip
// Description:  A menu strip designed to work along with the layout control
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
// Name              |   Date     | Comments
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS {
	/// <summary>
	/// 
	/// </summary>
	public ref class LayoutMenuStrip : MenuStrip
{
	#pragma region Private Variables

	private: PrintLayOutControl^ _layoutControl;
	private: ToolStripMenuItem^ _fileMenu;
	private: ToolStripMenuItem^ _new;
	private: ToolStripMenuItem^ _open;
	private: ToolStripMenuItem^ _save;
	private: ToolStripMenuItem^ _saveAs;
	private: ToolStripMenuItem^ _selectPrinter;
	private: ToolStripMenuItem^ _pageSetup;
	private: ToolStripMenuItem^ _print;
	private: ToolStripMenuItem^ _close;

	private: ToolStripMenuItem^ _selectMenu;
	private: ToolStripMenuItem^ _selectAll;
	private: ToolStripMenuItem^ _selectNone;
	private: ToolStripMenuItem^ _selectInvert;
	private: ToolStripMenuItem^ _selectMoveUp;
	private: ToolStripMenuItem^ _selectMoveDown;
	private: ToolStripMenuItem^ _selectDelete;
	private: ToolStripMenuItem^ _selectConvert;

	private: ToolStripMenuItem^ _viewMenu;
	private: ToolStripMenuItem^ _zoomIn;
	private: ToolStripMenuItem^ _zoomOut;
	private: ToolStripMenuItem^ _zoomFit;
	private: ToolStripMenuItem^ _showMargin;
	private: ToolStripMenuItem^ _toolbars;
	private: ToolStripMenuItem^ _zoomToolbar;
	private: ToolStripMenuItem^ _docToolbar;
	private: ToolStripMenuItem^ _mapToolbar;
	private: ToolStripMenuItem^ _insertToolbar;
	private: ToolStripMenuItem^ _refresh;

	/// <summary>
	/// Fires when the user clicks the close button on this menu strip
	/// </summary>
	public: 
		event EventHandler CloseClicked;

	#pragma endregion

	#pragma region Constructor

		/// <summary>
		/// Creates an instance of the toolstrip
		/// </summary>
	public: 
	LayoutMenuStrip()
	{
		InitializeComponent();
	}
protected:
	/// <summary>
	/// Clean up any resources being used.
	/// </summary>
	~LayoutMenuStrip()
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
		if (value == nullptr) return;
		_layoutControl = value;

		//Sets the Margin tool to checked depending on the property of the layoutcontrol
		if (_layoutControl->LayoutZoomToolStrip != nullptr)
		{
			if (_layoutControl->ShowMargin)
				_showMargin->Checked = true;
			else
				_showMargin->Checked = false;
		}

	//Sets the layoutzoom striptoolbar button to checked if its visible
	if (_layoutControl->LayoutZoomToolStrip != nullptr)
	{
		if (_layoutControl->LayoutZoomToolStrip->Visible)
			_zoomToolbar->Checked = true;
		else
			_zoomToolbar->Checked = false;
	}

	//Sets the layout doc toolbar button to checked if its visible
	if (_layoutControl->LayoutDocToolStrip != nullptr)
	{
		if (_layoutControl->LayoutDocToolStrip->Visible)
			_docToolbar->Checked = true;
		else
			_docToolbar->Checked = false;
	}

	_layoutControl->SelectionChanged += LayoutControlSelectionChanged;

	}
	}

	#pragma endregion
		private:
			/// <summary>
			/// Required designer variable.
			/// </summary>
	System::ComponentModel::Container ^components;

	#pragma region Windows Form Designer generated code

		private: 
	void InitializeComponent()
	{
		this->SuspendLayout();

		//File Menu
		_fileMenu = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripFile);
		_new = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripNew);
		_new->Image = Images::file_new;
		_new->Click += gcnew EventHandler(_New_Click);
		_fileMenu->DropDownItems->Add(_new);
		_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_open = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripOpen);
		_open->Image = Images::FolderOpen;
		_open->Click += gcnew EventHandler(_Open_Click);
		_fileMenu->DropDownItems->Add(_open);
		_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_save = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSave);
		_save->Image = Images::save::ToBitmap();
		_save->Click += gcnew EventHandler(_Save_Click);
		_fileMenu->DropDownItems->Add(_save);
		_saveAs = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSaveAs);
		_saveAs->Image = Images::file_saveas;
		_saveAs->Click += gcnew EventHandler(_SaveAs_Click);
		_fileMenu->DropDownItems->Add(_saveAs);
		_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_selectPrinter = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectPrinter);
		_selectPrinter->Click += gcnew EventHandler(_SelectPrinter_Click);
		_fileMenu->DropDownItems->Add(_selectPrinter);
		_pageSetup = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuPageSetup);
		_pageSetup->Image = Images::PageSetup::ToBitmap();
		_pageSetup->Click += gcnew EventHandler(_PageSetup_Click);
		_fileMenu->DropDownItems->Add(_pageSetup);
		_print = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripPrint);
		_print->Image = Images::printer;
		_print->Click += gcnew EventHandler(_Print_Click);
		_fileMenu->DropDownItems->Add(_print);
		_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_close = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripClose);
		_close->Click += gcnew EventHandler(_Close_Click);
		_close->Image = Images::file_close;
		_fileMenu->DropDownItems->Add(_close);
		this->Items->Add(_fileMenu);

		//The Select Menu
		_selectMenu = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelect);
		_selectAll = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectAll);
		_selectAll->Image = Images::select_all;
		_selectAll->Click += gcnew EventHandler(_SelectAll_Click);
		_selectMenu->DropDownItems->Add(_selectAll);
		_selectNone = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectNone);
		_selectNone->Image = Images::select_none;
		_selectNone->Click += gcnew EventHandler(_SelectNone_Click);
		_selectMenu->DropDownItems->Add(_selectNone);
		_selectInvert = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectInvert);
		_selectInvert->Click += gcnew EventHandler(_SelectInvert_Click);
		_selectMenu->DropDownItems->Add(_selectInvert);
		_selectMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_selectMoveUp = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectMoveUp);
		_selectMoveUp->Image = Images::up;
		_selectMoveUp->Click += gcnew EventHandler(_SelectMoveUp_Click);
		_selectMenu->DropDownItems->Add(_selectMoveUp);
		_selectMoveDown = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectMoveDown);
		_selectMoveDown->Image = Images::down;
		_selectMoveDown->Click += gcnew EventHandler(_SelectMoveDown_Click);
		_selectMenu->DropDownItems->Add(_selectMoveDown);
		_selectMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_selectDelete = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectDelete);
		_selectDelete->Image = Images::mnuLayerClear;
		_selectDelete->Click += gcnew EventHandler(_SelectDelete_Click);
		_selectMenu->DropDownItems->Add(_selectDelete);
		_selectMenu->DropDownItems->Add(gcnew ToolStripSeparator());
		_selectConvert = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectConvert);
		_selectConvert->Click += gcnew EventHandler(_SelectConvert_Click);
		_selectConvert->Enabled = false;
		_selectMenu->DropDownItems->Add(_selectConvert);
		this->Items->Add(_selectMenu);

		//View Menu
		_viewMenu = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripView);

		_zoomIn = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomIn);
		_zoomIn->Image = Images::layout_zoom_in::ToBitmap();
		_zoomIn->Click += gcnew EventHandler(_ZoomIn_Click);
		_viewMenu->DropDownItems->Add(_zoomIn);

		_zoomOut = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomOut);
		_zoomOut->Image = Images::layout_zoom_out::ToBitmap();
		_zoomOut->Click += gcnew EventHandler(_ZoomOut_Click);
		_viewMenu->DropDownItems->Add(_zoomOut);

		_zoomFit = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomFull);
		_zoomFit->Image = Images::layout_zoom_full_extent::ToBitmap();
		_zoomFit->Click += gcnew EventHandler(_ZoomFit_Click);
		_viewMenu->DropDownItems->Add(_zoomFit);

		_viewMenu->DropDownItems->Add(gcnew ToolStripSeparator());

		_showMargin = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripShowMargin);
		_showMargin->CheckOnClick = true;
		_showMargin->CheckedChanged += gcnew EventHandler(_showMargin_CheckedChanged);
		_viewMenu->DropDownItems->Add(_showMargin);

		_viewMenu->DropDownItems->Add(gcnew ToolStripSeparator());

		_toolbars = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripToolbars);
		_viewMenu->DropDownItems->Add(_toolbars);

		_docToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripDocToolbar);
		_docToolbar->Checked = true;
		_docToolbar->CheckOnClick = true;
		_docToolbar->CheckedChanged += gcnew EventHandler(_DocToolbar_CheckedChanged);
		_toolbars->DropDownItems->Add(_docToolbar);

		_zoomToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomToolbar);
		_zoomToolbar->Checked = true;
		_zoomToolbar->CheckOnClick = true;
		_zoomToolbar->CheckedChanged += gcnew EventHandler(_ZoomToolbar_CheckedChanged);
		_toolbars->DropDownItems->Add(_zoomToolbar);

		_mapToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripMapToolbar);
		_mapToolbar->Checked = true;
		_mapToolbar->CheckOnClick = true;
		_mapToolbar->CheckedChanged += gcnew EventHandler(_MapToolbar_CheckedChanged);
		_toolbars->DropDownItems->Add(_mapToolbar);

		_insertToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripInsertToolbar);
		_insertToolbar->Checked = true;
		_insertToolbar->CheckOnClick = true;
		_insertToolbar->CheckedChanged += gcnew EventHandler(_InsertToolbar_CheckedChanged);
		_toolbars->DropDownItems->Add(_insertToolbar);

		_viewMenu->DropDownItems->Add(gcnew ToolStripSeparator());

		_refresh = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripRefresh);
		_refresh->Click += gcnew EventHandler(_Refresh_Click);
		_viewMenu->DropDownItems->Add(_refresh);

		this->Items->Add(_viewMenu);

		this->ResumeLayout();
	}

	#pragma endregion

	#pragma region----------------------File Menu Events

		void _new_Click(Object^ sender, EventArgs^ e)
		{
			_layoutControl->NewLayout(true);
		}

	void _Open_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->LoadLayout(true);
	}

	void _Save_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->SaveLayout(false);
	}

	void _SaveAs_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->SaveLayout(true);
	}

	void _SelectPrinter_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ShowChoosePrinterDialog();
	}

	void _PageSetup_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ShowPageSetupDialog();
	}

	void _Print_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->Print();
	}

	void _Close_Click(Object^ sender, EventArgs^ e)
	{
		if (CloseClicked != nullptr)
			CloseClicked(this, nullptr);
	}

	#pragma endregion

	#pragma region----------------------Selection Menu Events

	void _SelectConvert_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ConvertSelectedToBitmap();
	}

	void _SelectDelete_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->DeleteSelected();
	}

	void _SelectMoveDown_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->MoveSelectionDown();
	}

	void _SelectMoveUp_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->MoveSelectionUp();
	}

	void _SelectInvert_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->InvertSelection();
	}

	void _SelectNone_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ClearSelection();
	}

	void _SelectAll_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->SelectAll();
	}

	#pragma endregion

	#pragma region----------------------View Menu Events

		void _Refresh_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->RefreshElements();
	}

	void _InsertToolbar_CheckedChanged(Object^ sender, EventArgs^ e)
	{
		if (_insertToolbar->Checked)
			_layoutControl->LayoutInsertToolStrip.Visible = true;
		else
			_layoutControl->LayoutInsertToolStrip.Visible = false;
	}

	void _MapToolbar_CheckedChanged(Object^ sender, EventArgs^ e)
	{
		if (_mapToolbar->Checked)
			_layoutControl->LayoutMapToolStrip.Visible = true;
		else
			_layoutControl->LayoutMapToolStrip.Visible = false;
	}

	void _showMargin_CheckedChanged(Object^ sender, EventArgs^ e)
	{
		if (_showMargin->Checked)
			_layoutControl->ShowMargin = true;
		else
			_layoutControl->ShowMargin = false;
	}

	void _ZoomToolbar_CheckedChanged(Object^ sender, EventArgs^ e)
	{
		if (_zoomToolbar->Checked)
			_layoutControl->LayoutZoomToolStrip.Visible = true;
		else
			_layoutControl->LayoutZoomToolStrip.Visible = false;
	}

	void _DocToolbar_CheckedChanged(Object^ sender, EventArgs^ e)
	{
		if (_docToolbar->Checked)
			_layoutControl->LayoutDocToolStrip.Visible = true;
		else
			_layoutControl->LayoutDocToolStrip.Visible = false;
	}

	void _ZoomIn_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ZoomIn();
	}

	void _ZoomOut_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ZoomOut();
	}

	void _ZoomFit_Click(Object^ sender, EventArgs^ e)
	{
		_layoutControl->ZoomFitToScreen();
	}

	#pragma endregion

		//Enables and disables the convert selected to bitmap option if the selection changes above or below 1
		void LayoutControlSelectionChanged(Object^ sender, EventArgs^ e)
	{
		if (_layoutControl->SelectedLayoutElements->Count == 1)
			_selectConvert->Enabled = true;
		else
			_selectConvert->Enabled = false;
	}

}
}
