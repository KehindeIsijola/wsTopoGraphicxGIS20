#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class SymbolSizeChooser; } }
namespace TopoGraphicxGIS { namespace Components { ref class Size2DDialog; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/14/2009 11:22:04 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A user control that is specifically designed to control the point sizes
		/// </summary>
		[DefaultEvent("SelectedSizeChanged"), ToolboxBitmap(SizeControl::typeid, "UserControl.ico")]
		public ref class SizeControl : UserControl
		{

			#pragma region Events

			/// <summary>
			/// Occurs when the size changes on this control, ether through applying changes in the dialog or else
			/// by selecting one of the pre-configured sizes.
			/// </summary>
		public:
			event EventHandler ^SelectedSizeChanged;

			#pragma endregion

		private:
			#pragma region variables

			System::Windows::Forms::GroupBox ^grpSize;
			System::Windows::Forms::Button ^btnEdit;

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;
			SymbolSizeChooser ^scSizes;
			Size2DDialog ^_editDialog;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the size control
			/// </summary>
		public:
			virtual ~SizeControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!SizeControl()
			{
				this->DisposeObject(false);
			}

		public:
			SizeControl();





			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbol to use when drawing the various sizes
			/// </summary>
		public:
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), Browsable(false)]
			property ISymbol ^Symbol
			{
				ISymbol ^get();
				void set(ISymbol ^value);
			}

			#pragma endregion


			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the SizeChanged event
			/// </summary>
		protected:
			virtual void OnSelectedSizeChanged();


			#pragma endregion

			#pragma region Event Handlers


		private:
			void btnEdit_Click(Object ^sender, EventArgs ^e);

			void _editDialog_ChangesApplied(Object ^sender, EventArgs ^e);

			void scSizes_SelectedSizeChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

		};
	}
}
