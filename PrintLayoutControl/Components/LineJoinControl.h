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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/4/2009 1:56:04 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// LineJoinControl
		/// </summary>
		[DefaultEvent("ValueChanged"), DefaultProperty("Value"), ToolboxBitmap(LineJoinControl::typeid, "UserControl.ico")]
		public ref class LineJoinControl : UserControl
		{

			#pragma region Events

			/// <summary>
			/// Occurs when one of the radio buttons is clicked, changing the current value.
			/// </summary>
		public:
			event EventHandler ^ValueChanged;

			#pragma endregion


			#pragma region Private Variables

		private:
			GroupBox ^grpLineJoins;
			RadioButton ^radBevel;
			RadioButton ^radRound;
			RadioButton ^radMiter;
			LineJoinTypes ^_joinType;
			IContainer ^components = nullptr;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LineJoinControl
			/// </summary>
		public:
			virtual ~LineJoinControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!LineJoinControl()
			{
				this->DisposeObject(false);
			}

		public:
			LineJoinControl();

			#pragma endregion

			#pragma region Methods

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string text
			/// </summary>
		public:
			property String ^Text
			{
				virtual String ^get() override;
				virtual void set(String ^value) override;
			}

			/// <summary>
			/// Gets or sets the current line join type shown by the control.
			/// </summary>
			property LineJoinTypes ^Value
			{
				LineJoinTypes ^get();
				void set(LineJoinTypes ^value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Disposes child elements as well
			/// </summary>
			/// <param name="disposing"></param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the on value changed event
			/// </summary>
		protected:
			virtual void OnValueChanged();

			#pragma endregion

		private:
			void radMiter_CheckedChanged(Object ^sender, EventArgs ^e);


			void radRound_CheckedChanged(Object ^sender, EventArgs ^e);

			void radBevel_CheckedChanged(Object ^sender, EventArgs ^e);

		};
	}
}
