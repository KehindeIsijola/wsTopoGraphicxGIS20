#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ColorButton; } }
namespace TopoGraphicxGIS { namespace Components { ref class RampSlider; } }
namespace TopoGraphicxGIS { namespace Components { ref class DoubleBox; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/21/2009 10:46:15 AM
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
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A collection of controls that are specifically designed to work with the outline on a polygon.
		/// </summary>
		[DefaultEvent("OutlineChanged"), ToolboxBitmap(OutlineControl::typeid, "UserControl.ico")]
		public ref class OutlineControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when any of the symbolic aspects of this control are changed.
			/// </summary>
		public:
			event EventHandler ^OutlineChanged;

			/// <summary>
			/// Occurs specifically when changes are applied from the line symbolizer editor
			/// </summary>
			event EventHandler ^ChangesApplied;

			#pragma endregion

			#pragma region Private Variables
		private:
			System::Windows::Forms::GroupBox ^grpOutline;
			System::Windows::Forms::Button ^btnEditOutline;
			ColorButton ^cbOutlineColor;
			RampSlider ^sldOutlineOpacity;
			System::Windows::Forms::Label ^label2;
			DoubleBox ^dbxOutlineWidth;
			System::Windows::Forms::CheckBox ^chkUseOutline;
			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;
			IPattern ^_original;
			IPattern ^_pattern;
			bool _ignoreChanges = false;

			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~OutlineControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!OutlineControl()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new, blank instanceo of the outline control
			/// </summary>
		public:
			OutlineControl();

			/// <summary>
			/// Creates an outline control that uses the specified pattern to define its configuration.
			/// </summary>
			/// <param name="pattern">The pattern that will be modified during changes.</param>
			OutlineControl(IPattern ^pattern);

			/// <summary>
			/// Creates an outline control that uses the specified pattern to define its configuration.
			/// </summary>
			/// <param name="display">The pattern that will be modified during changes.</param>
			/// <param name="original">When apply changes are clicked, the map will be updated when these changes are copied over.</param>
			OutlineControl(IPattern ^original, IPattern ^display);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the pattern for this control
			/// </summary>
			property IPattern ^Pattern
			{
				IPattern ^get();
				void set(IPattern ^value);
			}

			#pragma endregion

			#pragma region Private Functions


		private:
			void UpdateOutlineControls();

			#pragma endregion

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the OutlineChanged event
			/// </summary>
		protected:
			virtual void OnOutlineChanged();

			/// <summary>
			/// Fires the OutlineChanged event
			/// </summary>
			virtual void OnChangesApplied();

			#pragma endregion

			#pragma region EventHandlers

		private:
			void chkUseOutline_CheckedChanged(Object ^sender, EventArgs ^e);


			void btnEditOutline_Click(Object ^sender, EventArgs ^e);

			void dlg_ChangesApplied(Object ^sender, EventArgs ^e);

			void dbxOutlineWidth_TextChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

			void sldOutlineOpacity_ValueChanged(Object ^sender, EventArgs ^e);

			void cbOutlineColor_ColorChanged(Object ^sender, EventArgs ^e);




		};
	}
}
