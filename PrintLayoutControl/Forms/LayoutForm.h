#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Forms.LayoutForm
// Description:  A form that shows the TopoGraphicxGIS layout
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is by Brian Marchionni Aug 2009
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// This is the primary form where the print layout content is organized before printing
		/// </summary>
		public ref class LayoutForm : System::Windows::Forms::Form
		{

		private:
			ToolStripContainer ^_toolStripContainer1;
			SplitContainer ^_splitContainer1;
			Layout::LayoutPropertyGrid ^_layoutPropertyGrid1;
			SplitContainer ^_splitContainer2;
			Layout::LayoutDocToolStrip ^_layoutDocToolStrip1;
			Layout::LayoutControl ^_layoutControl1;
			Layout::LayoutListBox ^_layoutListBox1;
			Layout::LayoutMenuStrip ^_layoutMenuStrip1;
			Layout::LayoutInsertToolStrip ^_layoutInsertToolStrip1;
			Layout::LayoutZoomToolStrip ^_layoutZoomToolStrip1;
			Layout::LayoutMapToolStrip ^_layoutMapToolStrip1;

			/// <summary>
			/// Default constructor for creating a new instance of hte Layout form
			/// </summary>
		public:
			virtual ~LayoutForm()
			{
				this->DisposeObject(true);
			}

		private protected:
			!LayoutForm()
			{
				this->DisposeObject(false);
			}

		public:
			LayoutForm();

			/// <summary>
			/// Gets or sets the map that will be used in the layout
			/// </summary>
			property Map::Map ^MapControl
			{
				Map::Map ^get();
				void set(Map::Map ^value);
			}

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			void layoutMenuStrip1_CloseClicked(Object ^sender, EventArgs ^e);

			void LayoutForm_FormClosing(Object ^sender, FormClosingEventArgs ^e);

			void layoutControl1_FilenameChanged(Object ^sender, EventArgs ^e);

			#pragma endregion
		};
	}
}
