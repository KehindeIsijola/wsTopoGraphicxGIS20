#pragma once

#include <vector>
#include <stdexcept>
#include <any>

using namespace MapWinGIS;

namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.ComponentModel.ToolboxItem(true)] public partial class GeoCoderControl: UserControl
			class GeoCoderControl : public UserControl
			{
			private:
				AxMapWinGIS::AxMap *map = nullptr;


				/// <summary>
				/// Creates a new instance of the GeoCoderControl
				/// </summary>
			public:
				virtual ~GeoCoderControl()
				{
					this->Dispose(true);

					delete map;
					delete components;
					delete label1;
					delete txtFind;
					delete label2;
					delete label3;
					delete txtLong;
					delete txtLat;
					delete label4;
					delete label5;
					delete chkShowAll;
					delete listBox1;
					delete label6;
				}

				GeoCoderControl();

				/// <summary>
				/// Assign axmap control to geocoder
				/// </summary>
				void setAxMap(AxMapWinGIS::AxMap *value);

				/// <summary>
				/// Updates position on map
				/// </summary>
			private:
				void txtLat_KeyPress(std::any sender, KeyPressEventArgs *e);

				/// <summary>
				/// Runs geocoding task based upon user input
				/// </summary>
				void txtFind_KeyPress(std::any sender, KeyPressEventArgs *e);

			public:
				void ShowAll(std::any obj);

				/// <summary>
				/// Updates position 
				/// </summary>
			private:
				void UpdateMapPosition(double lat, double lng);

				/// <summary>
				/// Zooms to location
				/// </summary>
				void listBox1_MouseDoubleClick_1(std::any sender, MouseEventArgs *e);



				/// <summary> 
				/// Required designer variable.
				/// </summary>
				System::ComponentModel::IContainer *components = nullptr;

				/// <summary> 
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
				void Dispose(bool disposing);

		//		#region Component Designer generated code

				/// <summary> 
				/// Required method for Designer support - do not modify 
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

		//		#endregion

				System::Windows::Forms::Label *label1;
				System::Windows::Forms::TextBox *txtFind;
				System::Windows::Forms::Label *label2;
				System::Windows::Forms::Label *label3;
				System::Windows::Forms::TextBox *txtLong;
				System::Windows::Forms::TextBox *txtLat;
				System::Windows::Forms::Label *label4;
				System::Windows::Forms::Label *label5;
				System::Windows::Forms::CheckBox *chkShowAll;
			public:
				System::Windows::Forms::ListBox *listBox1;
			private:
				System::Windows::Forms::Label *label6;
			};
		}
	}
}
