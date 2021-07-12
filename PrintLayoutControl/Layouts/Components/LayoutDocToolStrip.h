#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Layout { ref class LayoutControl; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.LayoutDocToolStrip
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
// The Original Code is TopoGraphicxGIS.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Aug, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::Collections::Generic;
//using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		/// <summary>
		/// A Brian Marchioni original toolstrip... preloaded with content.
		/// </summary>
		public ref class LayoutDocToolStrip : ToolStrip
		{
			#pragma region "Private Variables"

		private:
			TopoGraphicxGIS::Layout::LayoutControl ^_layoutControl;
			ToolStripButton ^_btnNew;
			ToolStripButton ^_btnOpen;
			ToolStripButton ^_btnSave;
			ToolStripButton ^_btnSaveAs;
			ToolStripButton ^_btnPrint;

			#pragma endregion

			#pragma region "Constructor"

			/// <summary>
			/// Creates an instance of the toolstrip
			/// </summary>
		public:
			LayoutDocToolStrip();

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

		private:
			void InitializeComponent();


			#pragma region "Envent Handlers"

			//Fires the print method on the layoutcontrol
			void _btnPrint_Click(Object ^sender, EventArgs ^e);

			//Fires the saveas method on the layoutcontrol
			void _btnSaveAs_Click(Object ^sender, EventArgs ^e);

			//Fires the save method on the layoutcontrol
			void _btnSave_Click(Object ^sender, EventArgs ^e);

			//Fires the new method on the layoutcontrol
			void _btnNew_Click(Object ^sender, EventArgs ^e);

			//Fires the open method on the layoutcontrol
			void _btnOpen_Click(Object ^sender, EventArgs ^e);

			#pragma endregion
		};
	}
}

