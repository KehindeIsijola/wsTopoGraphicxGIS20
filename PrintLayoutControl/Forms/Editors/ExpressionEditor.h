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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/30/2009 11:32:00 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// ExpressionEditor
		/// </summary>
		public ref class ExpressionEditor : UITypeEditor
		{
			#pragma region Private Variables

		private:
			System::ComponentModel::ITypeDescriptorContext ^_context;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ExpressionEditor
			/// </summary>
		public:
			ExpressionEditor();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This describes how to launch the form etc.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
			virtual Object ^EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value) override;

		private:
			void dlgExpression_ChangesApplied(Object ^sender, EventArgs ^e);

			/// <summary>
			/// This tells the editor that it should open a dialog form when editing the value from a ... button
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
