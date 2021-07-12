#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class FontFamilyDropDown; } }

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A control that is specifically designed to allow choosing a font family name
		/// </summary>
		[DefaultEvent("SelectedItemChanged"), DefaultProperty("SelectedFamily"), ToolboxBitmap(FontFamilyControl::typeid, "UserControl.ico")]
		public ref class FontFamilyControl : UserControl
		{
			/// <summary>
			/// Event
			/// </summary>
		public:
			event EventHandler ^SelectedItemChanged;

			/// <summary>
			/// Creates a new instance of the Font Family control, pre-loading a font drop down.
			/// </summary>
			virtual ~FontFamilyControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!FontFamilyControl()
			{
				this->DisposeObject(false);
			}

		public:
			FontFamilyControl();

			/// <summary>
			/// Gets or sets the currently selected font family name.
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^SelectedFamily
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets the selected family name as a FontFamily object
			/// </summary>
			/// <returns>A FontFamily object</returns>
			FontFamily ^GetSelectedFamily();

		private:
			void ffdNames_SelectedValueChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Throws a new event when the selected item changed.
			/// </summary>
		protected:
			virtual void OnSelectedItemChanged();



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

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion

			FontFamilyDropDown ^ffdNames;
		};
	}
}
