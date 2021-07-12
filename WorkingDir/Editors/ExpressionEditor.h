#pragma once

#include <string>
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/30/2009 11:32:00 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// ExpressionEditor
		/// </summary>
		class ExpressionEditor : public UITypeEditor
		{
	//		#region Private Variables

		private:
			System::ComponentModel::ITypeDescriptorContext *_context;

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of ExpressionEditor
			/// </summary>
		public:
			virtual ~ExpressionEditor()
			{
				delete _context;
			}

			ExpressionEditor();

	//		#endregion

	//		#region Methods

			/// <summary>
			/// This describes how to launch the form etc.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
			std::any EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value) override;

		private:
			void dlgExpression_ChangesApplied(std::any sender, EventArgs *e);

			/// <summary>
			/// This tells the editor that it should open a dialog form when editing the value from a ... button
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
