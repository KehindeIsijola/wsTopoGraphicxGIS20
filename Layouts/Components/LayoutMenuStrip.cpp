#include "LayoutMenuStrip.h"
#include "LayoutControl.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{

		LayoutMenuStrip::LayoutMenuStrip()
		{
			InitializeComponent();
		}

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutMenuStrip::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutMenuStrip::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutControl = value;

			//Sets the Margin tool to checked depending on the property of the layoutcontrol
			if (_layoutControl->LayoutZoomToolStrip != nullptr)
			{
				if (_layoutControl->ShowMargin)
				{
					_showMargin->Checked = true;
				}
				else
				{
					_showMargin->Checked = false;
				}
			}

			//Sets the layoutzoom striptoolbar button to checked if its visible
			if (_layoutControl->LayoutZoomToolStrip != nullptr)
			{
				if (_layoutControl->LayoutZoomToolStrip->Visible)
				{
					_zoomToolbar->Checked = true;
				}
				else
				{
					_zoomToolbar->Checked = false;
				}
			}

			//Sets the layout doc toolbar button to checked if its visible
			if (_layoutControl->LayoutDocToolStrip != nullptr)
			{
				if (_layoutControl->LayoutDocToolStrip->Visible)
				{
					_docToolbar->Checked = true;
				}
				else
				{
					_docToolbar->Checked = false;
				}
			}

			_layoutControl->SelectionChanged += gcnew System::EventHandler(this, &LayoutMenuStrip::LayoutControlSelectionChanged);

		}

		void LayoutMenuStrip::InitializeComponent()
		{
			this->SuspendLayout();

			//File Menu
			_fileMenu = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripFile);
			_new = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripNew);
			_new->Image = Images::file_new;
			_new->Click += gcnew EventHandler(this, &LayoutMenuStrip::_New_Click);
			_fileMenu->DropDownItems->Add(_new);
			_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_open = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripOpen);
			_open->Image = Images::FolderOpen;
			_open->Click += gcnew EventHandler(this, &LayoutMenuStrip::_Open_Click);
			_fileMenu->DropDownItems->Add(_open);
			_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_save = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSave);
			_save->Image = Images::save::ToBitmap();
			_save->Click += gcnew EventHandler(this, &LayoutMenuStrip::_Save_Click);
			_fileMenu->DropDownItems->Add(_save);
			_saveAs = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSaveAs);
			_saveAs->Image = Images::file_saveas;
			_saveAs->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SaveAs_Click);
			_fileMenu->DropDownItems->Add(_saveAs);
			_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_selectPrinter = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectPrinter);
			_selectPrinter->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectPrinter_Click);
			_fileMenu->DropDownItems->Add(_selectPrinter);
			_pageSetup = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuPageSetup);
			_pageSetup->Image = Images::PageSetup::ToBitmap();
			_pageSetup->Click += gcnew EventHandler(this, &LayoutMenuStrip::_PageSetup_Click);
			_fileMenu->DropDownItems->Add(_pageSetup);
			_print = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripPrint);
			_print->Image = Images::printer;
			_print->Click += gcnew EventHandler(this, &LayoutMenuStrip::_Print_Click);
			_fileMenu->DropDownItems->Add(_print);
			_fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_close = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripClose);
			_close->Click += gcnew EventHandler(this, &LayoutMenuStrip::_Close_Click);
			_close->Image = Images::file_close;
			_fileMenu->DropDownItems->Add(_close);
			this->Items->Add(_fileMenu);

			//The Select Menu
			_selectMenu = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelect);
			_selectAll = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectAll);
			_selectAll->Image = Images::select_all;
			_selectAll->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectAll_Click);
			_selectMenu->DropDownItems->Add(_selectAll);
			_selectNone = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectNone);
			_selectNone->Image = Images::select_none;
			_selectNone->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectNone_Click);
			_selectMenu->DropDownItems->Add(_selectNone);
			_selectInvert = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectInvert);
			_selectInvert->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectInvert_Click);
			_selectMenu->DropDownItems->Add(_selectInvert);
			_selectMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_selectMoveUp = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectMoveUp);
			_selectMoveUp->Image = Images::up;
			_selectMoveUp->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectMoveUp_Click);
			_selectMenu->DropDownItems->Add(_selectMoveUp);
			_selectMoveDown = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectMoveDown);
			_selectMoveDown->Image = Images::down;
			_selectMoveDown->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectMoveDown_Click);
			_selectMenu->DropDownItems->Add(_selectMoveDown);
			_selectMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_selectDelete = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectDelete);
			_selectDelete->Image = Images::mnuLayerClear;
			_selectDelete->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectDelete_Click);
			_selectMenu->DropDownItems->Add(_selectDelete);
			_selectMenu->DropDownItems->Add(gcnew ToolStripSeparator());
			_selectConvert = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripSelectConvert);
			_selectConvert->Click += gcnew EventHandler(this, &LayoutMenuStrip::_SelectConvert_Click);
			_selectConvert->Enabled = false;
			_selectMenu->DropDownItems->Add(_selectConvert);
			this->Items->Add(_selectMenu);

			//View Menu
			_viewMenu = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripView);

			_zoomIn = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomIn);
			_zoomIn->Image = Images::layout_zoom_in::ToBitmap();
			_zoomIn->Click += gcnew EventHandler(this, &LayoutMenuStrip::_ZoomIn_Click);
			_viewMenu->DropDownItems->Add(_zoomIn);

			_zoomOut = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomOut);
			_zoomOut->Image = Images::layout_zoom_out::ToBitmap();
			_zoomOut->Click += gcnew EventHandler(this, &LayoutMenuStrip::_ZoomOut_Click);
			_viewMenu->DropDownItems->Add(_zoomOut);

			_zoomFit = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomFull);
			_zoomFit->Image = Images::layout_zoom_full_extent::ToBitmap();
			_zoomFit->Click += gcnew EventHandler(this, &LayoutMenuStrip::_ZoomFit_Click);
			_viewMenu->DropDownItems->Add(_zoomFit);

			_viewMenu->DropDownItems->Add(gcnew ToolStripSeparator());

			_showMargin = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripShowMargin);
			_showMargin->CheckOnClick = true;
			_showMargin->CheckedChanged += gcnew EventHandler(this, &LayoutMenuStrip::_showMargin_CheckedChanged);
			_viewMenu->DropDownItems->Add(_showMargin);

			_viewMenu->DropDownItems->Add(gcnew ToolStripSeparator());

			_toolbars = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripToolbars);
			_viewMenu->DropDownItems->Add(_toolbars);

			_docToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripDocToolbar);
			_docToolbar->Checked = true;
			_docToolbar->CheckOnClick = true;
			_docToolbar->CheckedChanged += gcnew EventHandler(this, &LayoutMenuStrip::_DocToolbar_CheckedChanged);
			_toolbars->DropDownItems->Add(_docToolbar);

			_zoomToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripZoomToolbar);
			_zoomToolbar->Checked = true;
			_zoomToolbar->CheckOnClick = true;
			_zoomToolbar->CheckedChanged += gcnew EventHandler(this, &LayoutMenuStrip::_ZoomToolbar_CheckedChanged);
			_toolbars->DropDownItems->Add(_zoomToolbar);

			_mapToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripMapToolbar);
			_mapToolbar->Checked = true;
			_mapToolbar->CheckOnClick = true;
			_mapToolbar->CheckedChanged += gcnew EventHandler(this, &LayoutMenuStrip::_MapToolbar_CheckedChanged);
			_toolbars->DropDownItems->Add(_mapToolbar);

			_insertToolbar = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripInsertToolbar);
			_insertToolbar->Checked = true;
			_insertToolbar->CheckOnClick = true;
			_insertToolbar->CheckedChanged += gcnew EventHandler(this, &LayoutMenuStrip::_InsertToolbar_CheckedChanged);
			_toolbars->DropDownItems->Add(_insertToolbar);

			_viewMenu->DropDownItems->Add(gcnew ToolStripSeparator());

			_refresh = gcnew ToolStripMenuItem(MessageStrings::LayoutMenuStripRefresh);
			_refresh->Click += gcnew EventHandler(this, &LayoutMenuStrip::_Refresh_Click);
			_viewMenu->DropDownItems->Add(_refresh);

			this->Items->Add(_viewMenu);

			this->ResumeLayout();
		}

		void LayoutMenuStrip::_New_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->NewLayout(true);
		}

		void LayoutMenuStrip::_Open_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->LoadLayout(true);
		}

		void LayoutMenuStrip::_Save_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->SaveLayout(false);
		}

		void LayoutMenuStrip::_SaveAs_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->SaveLayout(true);
		}

		void LayoutMenuStrip::_SelectPrinter_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ShowChoosePrinterDialog();
		}

		void LayoutMenuStrip::_PageSetup_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ShowPageSetupDialog();
		}

		void LayoutMenuStrip::_Print_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->Print();
		}

		void LayoutMenuStrip::_Close_Click(Object ^sender, EventArgs ^e)
		{
			CloseClicked(this, nullptr);
		}

		void LayoutMenuStrip::_SelectConvert_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ConvertSelectedToBitmap();
		}

		void LayoutMenuStrip::_SelectDelete_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->DeleteSelected();
		}

		void LayoutMenuStrip::_SelectMoveDown_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->MoveSelectionDown();
		}

		void LayoutMenuStrip::_SelectMoveUp_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->MoveSelectionUp();
		}

		void LayoutMenuStrip::_SelectInvert_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->InvertSelection();
		}

		void LayoutMenuStrip::_SelectNone_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ClearSelection();
		}

		void LayoutMenuStrip::_SelectAll_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->SelectAll();
		}

		void LayoutMenuStrip::_Refresh_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->RefreshElements();
		}

		void LayoutMenuStrip::_InsertToolbar_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_insertToolbar->Checked)
			{
				_layoutControl->LayoutInsertToolStrip->Visible = true;
			}
			else
			{
				_layoutControl->LayoutInsertToolStrip->Visible = false;
			}
		}

		void LayoutMenuStrip::_MapToolbar_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_mapToolbar->Checked)
			{
				_layoutControl->LayoutMapToolStrip->Visible = true;
			}
			else
			{
				_layoutControl->LayoutMapToolStrip->Visible = false;
			}
		}

		void LayoutMenuStrip::_showMargin_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_showMargin->Checked)
			{
				_layoutControl->ShowMargin = true;
			}
			else
			{
				_layoutControl->ShowMargin = false;
			}
		}

		void LayoutMenuStrip::_ZoomToolbar_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_zoomToolbar->Checked)
			{
				_layoutControl->LayoutZoomToolStrip->Visible = true;
			}
			else
			{
				_layoutControl->LayoutZoomToolStrip->Visible = false;
			}
		}

		void LayoutMenuStrip::_DocToolbar_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_docToolbar->Checked)
			{
				_layoutControl->LayoutDocToolStrip->Visible = true;
			}
			else
			{
				_layoutControl->LayoutDocToolStrip->Visible = false;
			}
		}

		void LayoutMenuStrip::_ZoomIn_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ZoomIn();
		}

		void LayoutMenuStrip::_ZoomOut_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ZoomOut();
		}

		void LayoutMenuStrip::_ZoomFit_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ZoomFitToScreen();
		}

		void LayoutMenuStrip::LayoutControlSelectionChanged(Object ^sender, EventArgs ^e)
		{
			if (_layoutControl->SelectedLayoutElements->Count == 1)
			{
				_selectConvert->Enabled = true;
			}
			else
			{
				_selectConvert->Enabled = false;
			}
		}
	}
}
