#pragma once

#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/29/2009 11:11:45 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// LineSymbolizerEditor
		/// </summary>
		class StrokesEditor : public UITypeEditor
		{
	//		#region Private Variables
		private:
			ILineSymbolizer *original;
			ILineSymbolizer *editCopy;

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of LineSymbolizerEditor
			/// </summary>
		public:
			virtual ~StrokesEditor()
			{
				delete original;
				delete editCopy;
			}

			StrokesEditor();

	//		#endregion

	//		#region Methods

			/// <summary>
			/// Launches a form for editing the line symbolizer
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
			std::any EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value) override;

		private:
			void dialog_ChangesApplied(std::any sender, EventArgs *e);

			/// <summary>
			/// Specifies that a form will be used for editing (a Modal form behaves like a dialog)
			/// </summary>
			/// <param name="context"></param>
			/// <returns></returns>
		public:
			UITypeEditorEditStyle *GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context) override;

	//		#endregion

	//		#region Properties



	//		#endregion



		};
	}
}
