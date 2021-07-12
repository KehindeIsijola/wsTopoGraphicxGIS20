#pragma once

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A User control for entering double values into text boxes
		/// </summary>
		[DefaultEvent("TextChanged"), DefaultProperty("Value"), ToolboxBitmap(DoubleBox::typeid, "UserControl.ico")]
		public ref class DoubleBox : UserControl
		{
			/// <summary>
			/// Occurs when the user changes values in the text box
			/// </summary>
		public:
			event EventHandler ^TextChanged;
			/// <summary>
			/// Occurs either when changing from valid to invalid or when
			/// changing from invalid to valid.
			/// </summary>
			event EventHandler ^ValidChanged;

			#pragma region Private Variables

		private:
			bool _isValid = false;
			String ^_regularHelp;
			String ^_invalidHelp;
			Color ^_backColorRegular;
			Color ^_backColorInvalid;
			String ^_format;
			System::Windows::Forms::Label ^lblCaption;
			System::Windows::Forms::TextBox ^txtValue;
			System::Windows::Forms::ToolTip ^ttHelp;

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DoubleBox
			/// </summary>
		public:
			virtual ~DoubleBox()
			{
				this->DisposeObject(true);
			}

		private protected:
			!DoubleBox()
			{
				this->DisposeObject(false);
			}

		public:
			DoubleBox();

			#pragma endregion


			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the normal background color
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the normal background color to use")]
			property Color ^BackColorRegular
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the invalid background color
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the background color to use when the value is invalid")]
			property Color ^BackColorInvalid
			{
				Color ^get();
				void set(Color ^value);
			}


			/// <summary>
			/// Gets or sets the caption
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the string caption label")]
			property String ^Caption
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the string number format
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the string number format that controls how values appear")]
			property String ^NumberFormat
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets teh tool tip text help when this
			/// item has an invalid entry.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the help string that appears when the value is invalid.")]
			property String ^InvalidHelp
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating if the text in this box can be parsed 
			/// into a double precision value.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the boolean indicating if the initial entry is valid.")]
			property bool IsValid
			{
				bool get();
				void set(bool value);
			}





			/// <summary>
			/// Gets or sets the tool tip text for regular help
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the regular tool tip help string")]
			property String ^RegularHelp
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets the raw text entered in the textbox
			/// </summary>
			property String ^Text
			{
				virtual String ^get() override;
				virtual void set(String ^value) override;
			}

			/// <summary>
			/// Gets the currently entered double value.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the double precision floating point value to use for this control.")]
			property double Value
			{
				double get();
				void set(double value);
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
			/// Fires TextChanged
			/// </summary>
		protected:
			virtual void OnTextChanged();

			/// <summary>
			/// Fires ValidChanged
			/// </summary>
			virtual void OnValidChanged();

			#pragma endregion

			#pragma region Private Methods

		private:
			void txtValue_TextChanged(Object ^sender, EventArgs ^e);



			void MakeInvalid();

			void MakeValid();


			#pragma endregion

		};
	}
}
