#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/29/2009 11:11:45 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// LineSymbolizerEditor
		/// </summary>
		public ref class StrokesEditor : UITypeEditor
		{
			#pragma region Private Variables
		private:
			ILineSymbolizer ^original;
			ILineSymbolizer ^editCopy;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LineSymbolizerEditor
			/// </summary>
		public:
			StrokesEditor();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Launches a form for editing the line symbolizer
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
			virtual Object ^EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value) override;

		private:
			void dialog_ChangesApplied(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Specifies that a form will be used for editing (a Modal form behaves like a dialog)
			/// </summary>
			/// <param name="context"></param>
			/// <returns></returns>
		public:
			virtual UITypeEditorEditStyle GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context) override;

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
