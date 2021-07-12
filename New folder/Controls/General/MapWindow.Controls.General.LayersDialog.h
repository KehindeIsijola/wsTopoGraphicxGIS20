#pragma once

#include "../../MapWinInterfaces/Interfaces.h"
#include <string>
#include <vector>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }

// ----------------------------------------------------------------------------
// MapWindow.Controls.LayersControl: 
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace General
		{
			/// <summary>
			/// Provides functionality to choose layers from project or from open file dialog
			/// </summary>
			class LayersDialog : public Form
			{
				// refence to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				/// <summary>
				/// Creates a new instance of LayersDialog class, with no selected layers passed
				/// </summary>
				/// <param name="mapWin">Reference to MapWindow 4</param>
				/// <param name="layerTypes">Layer types to be included in the list</param>
			public:
				virtual ~LayersDialog()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete components;
					delete listView1;
					delete columnHeader1;
					delete checkBox1;
					delete btnOk;
					delete btnCancel;
				}

				LayersDialog(MapWindow::Interfaces::IMapWin *mapWin, std::vector<MapWindow::Interfaces::eLayerType> &layerTypes);

				/// <summary>
				/// Creates new instance of LayersDialog class
				/// </summary>
				/// <param name="mapWin">Reference to MapWindow 4</param>
				/// <param name="layerTypes">Layer types to be included in the list</param>
				/// <param name="selection">List of filesnames to be checked</param>
				LayersDialog(MapWindow::Interfaces::IMapWin *mapWin, std::vector<MapWindow::Interfaces::eLayerType> &layerTypes, IEnumerable<std::wstring> *selection);

				/// <summary>
				/// Selects/deselects all layers
				/// </summary>
			private:
				void checkBox1_CheckedChanged(std::any sender, EventArgs *e);

				/// <summary>
				/// Gets the list of selected layers (null if no layers were selected)
				/// </summary>
			public:
				IList<Layer*> *getSelectedLayers() const;

				/// <summary>
				/// Returns list of non-selected layers
				/// </summary>
				IList<Layer*> *getNonSelectedLayers() const;

				/// <summary>
				/// Closes the dialog, returns list of layers
				/// </summary>
			private:
				void btnOk_Click(std::any sender, EventArgs *e);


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

				System::Windows::Forms::ListView *listView1;
				System::Windows::Forms::ColumnHeader *columnHeader1;
				System::Windows::Forms::CheckBox *checkBox1;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnCancel;
			};
		}
	}
}
