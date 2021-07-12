#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Layout { ref class LayoutControl; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.LayoutMenyStrip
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
// The Original Code is TopoGraphicxGIS.dll Version 6.0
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

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		/// <summary>
		/// 
		/// </summary>
		public ref class LayoutMenuStrip : MenuStrip
		{
			#pragma region "Private Variables"

		private:
			TopoGraphicxGIS::Layout::LayoutControl ^_layoutControl;
			ToolStripMenuItem ^_fileMenu;
			ToolStripMenuItem ^_new;
			ToolStripMenuItem ^_open;
			ToolStripMenuItem ^_save;
			ToolStripMenuItem ^_saveAs;
			ToolStripMenuItem ^_selectPrinter;
			ToolStripMenuItem ^_pageSetup;
			ToolStripMenuItem ^_print;
			ToolStripMenuItem ^_close;

			ToolStripMenuItem ^_selectMenu;
			ToolStripMenuItem ^_selectAll;
			ToolStripMenuItem ^_selectNone;
			ToolStripMenuItem ^_selectInvert;
			ToolStripMenuItem ^_selectMoveUp;
			ToolStripMenuItem ^_selectMoveDown;
			ToolStripMenuItem ^_selectDelete;
			ToolStripMenuItem ^_selectConvert;

			ToolStripMenuItem ^_viewMenu;
			ToolStripMenuItem ^_zoomIn;
			ToolStripMenuItem ^_zoomOut;
			ToolStripMenuItem ^_zoomFit;
			ToolStripMenuItem ^_showMargin;
			ToolStripMenuItem ^_toolbars;
			ToolStripMenuItem ^_zoomToolbar;
			ToolStripMenuItem ^_docToolbar;
			ToolStripMenuItem ^_mapToolbar;
			ToolStripMenuItem ^_insertToolbar;
			ToolStripMenuItem ^_refresh;

			/// <summary>
			/// Fires when the user clicks the close button on this menu strip
			/// </summary>
		public:
			event EventHandler ^CloseClicked;

			#pragma endregion

			#pragma region "Constructor"

			/// <summary>
			/// Creates an instance of the toolstrip
			/// </summary>
			LayoutMenuStrip();

			#pragma endregion

			#pragma region "properties"

			/// <summary>
			/// The layout control associated with this toolstrip
			/// </summary>
			[Browsable(false)]
			property TopoGraphicxGIS::Layout::LayoutControl ^LayoutControl
			{
				TopoGraphicxGIS::Layout::LayoutControl ^get();
				void set(TopoGraphicxGIS::Layout::LayoutControl ^value);
			}

			#pragma endregion

			#pragma region Windows Form Designer generated code

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region ---------------------- File Menu Events

			void _New_Click(Object ^sender, EventArgs ^e);

			void _Open_Click(Object ^sender, EventArgs ^e);

			void _Save_Click(Object ^sender, EventArgs ^e);

			void _SaveAs_Click(Object ^sender, EventArgs ^e);

			void _SelectPrinter_Click(Object ^sender, EventArgs ^e);

			void _PageSetup_Click(Object ^sender, EventArgs ^e);

			void _Print_Click(Object ^sender, EventArgs ^e);

			void _Close_Click(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region ---------------------- Selection Menu Events

			void _SelectConvert_Click(Object ^sender, EventArgs ^e);

			void _SelectDelete_Click(Object ^sender, EventArgs ^e);

			void _SelectMoveDown_Click(Object ^sender, EventArgs ^e);

			void _SelectMoveUp_Click(Object ^sender, EventArgs ^e);

			void _SelectInvert_Click(Object ^sender, EventArgs ^e);

			void _SelectNone_Click(Object ^sender, EventArgs ^e);

			void _SelectAll_Click(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region ---------------------- View Menu Events

			void _Refresh_Click(Object ^sender, EventArgs ^e);

			void _InsertToolbar_CheckedChanged(Object ^sender, EventArgs ^e);

			void _MapToolbar_CheckedChanged(Object ^sender, EventArgs ^e);

			void _showMargin_CheckedChanged(Object ^sender, EventArgs ^e);

			void _ZoomToolbar_CheckedChanged(Object ^sender, EventArgs ^e);

			void _DocToolbar_CheckedChanged(Object ^sender, EventArgs ^e);

			void _ZoomIn_Click(Object ^sender, EventArgs ^e);

			void _ZoomOut_Click(Object ^sender, EventArgs ^e);

			void _ZoomFit_Click(Object ^sender, EventArgs ^e);

		   #pragma endregion

			//Enables and disables the convert selected to bitmap option if the selection changes above or below 1
			void LayoutControlSelectionChanged(Object ^sender, EventArgs ^e);

		};
	}
}
