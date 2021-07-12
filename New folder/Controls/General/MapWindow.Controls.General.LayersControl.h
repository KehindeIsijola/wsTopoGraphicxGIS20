#pragma once

#include <string>
#include <vector>
#include "tangible_event.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace General { class DataGridViewMW; } } }

// ----------------------------------------------------------------------------
// MapWindow.Controls.SelectLayerDialog: 
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace General
		{
			/// <summary>
			/// A dialog for layer selection  (eight from disk or from project)
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.ComponentModel.ToolboxItem(true)][ToolboxBitmap(typeof(OpenFileDialog))] public partial class LayersControl: UserControl
			class LayersControl : public UserControl
			{
				/// <summary>
				/// The type of the control (addtional information that is to be displayed)
				/// </summary>
			public:
				enum class CustomType
				{
					Default = 0,
					Projection = 1,
				};

		//		#region Declarations
				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// whether it's allowed to select multiple files
				bool m_multiselect = false;

				// list of selected names
				IEnumerable<std::wstring> *m_filenames = nullptr;

				// data grid view columns
				static constexpr int CMN_CHECK = 0;
				static constexpr int CMN_NAME = 1;
				static constexpr int CMN_CUSTOM = 2;

				// The type of the control (addtional info to be displayed)
				CustomType m_controlType = CustomType::Default;

		//		#endregion

		//		#region Properties
				/// <summary>
				/// Gets or sets multiselect property for Open file dialog
				/// </summary>
			public:
				virtual ~LayersControl()
				{
					this->Dispose(true);

					delete m_mapWin;
					delete m_filenames;
					delete components;
					delete dgv;
					delete btnOpen;
					delete btnAdd;
					delete btnRemove;
					delete btnClear;
					delete toolTip1;
					delete cmnCheck;
					delete Column1;
					delete cmnCustom;
				}

				bool getMultiselect() const;
				void setMultiselect(bool value);

				/// <summary>
				/// Gets index of the custom column
				/// </summary>
				int getCustomColumnIndex() const;

				/// <summary>
				/// Gets or sets the type of the control
				/// </summary>
				CustomType getControlType() const;
				void setControlType(CustomType value);

				/// <summary>
				/// Returns the list of selected filenames
				/// </summary>
				IEnumerable<std::wstring> *getFilenames() const;
		//		#endregion

				/// <summary>
				/// Creates a new instance of SelectLayerDilaog dialog
				/// </summary>
				LayersControl();

				/// <summary>
				/// Initializes the control with the instance of MapWindow class
				/// </summary>
				void Initialize(MapWindow::Interfaces::IMapWin *mapWin);

		//		#region Adding files
				/// <summary>
				/// Opens files from the folder
				/// </summary>
			private:
				void btnOpen_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Adds project layers from dialog
				/// </summary>
				void btnAdd_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Fills the list with the filenames
				/// </summary>
				void FillGrid();

				/// <summary>
				/// Autosizes the width of colums
				/// </summary>
				void AutoResizeColumns();

				/// <summary>
				/// A delegate for LayerAdded event
				/// </summary>
				/// <param name="filename">Filename of the datasource</param>
				/// <param name="rowIndex">Row index</param>
				using LayerAddedDelegate = std::function<void (const std::wstring &filename, DataGridView *dgv, int rowIndex)>;

				/// <summary>
				/// A delegate for layer removed event. No paramters so far, the goal is just to be able to update the buttons on the client form
				/// </summary>
				using LayerRemovedDelegate = std::function<void ()>;

				/// <summary>
				/// Event fired when a layer is added to the control
				/// </summary>
			public:
				TangibleEvent<LayerAddedDelegate> *LayerAdded = new TangibleEvent<LayerAddedDelegate>();

				/// <summary>
				/// Event which occurs wien layer is removed from control
				/// </summary>
				TangibleEvent<LayerRemovedDelegate> *LayerRemoved = new TangibleEvent<LayerRemovedDelegate>();

				/// <summary>
				/// Sends LayerAdded event to all listeners
				/// </summary>
			private:
				void FireLayerAdded(const std::wstring &filename, DataGridView *dgv, int rowIndex);

				/// <summary>
				/// Sends LayerAdded event to all listeners
				/// </summary>
				void FireLayerRemoved();

				/// <summary>
				/// Fills custom information
				/// </summary>
				void LayersControl_LayerAdded(const std::wstring &filename, DataGridView *dgv, int rowIndex);
		//		#endregion

		//		#region Update projection
				/// <summary>
				/// Update projection column for a specified layers
				/// </summary>
				void UpdateProjection(const std::wstring &filename, DataGridView *dgv, int rowIndex);

				/// <summary>
				/// Update projection column for all layers
				/// </summary>
			public:
				void UpdateProjections();
		//		#endregion

				/// <summary>
				/// Clears all the layers from the control
				/// </summary>
			private:
				void btnClear_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Removes the selected file
				/// </summary>
				void btnRemove_Click(std::any sender, EventArgs *e);

				/// <summary>
				/// Gets the name of the selected file in the control ot "" if no file is selected
				/// </summary>
			public:
				std::wstring getSelectedFilename() const;


				/// <summary> 
				/// Required designer variable.
				/// </summary>
			private:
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

				DataGridViewMW *dgv;
				System::Windows::Forms::Button *btnOpen;
				System::Windows::Forms::Button *btnAdd;
				System::Windows::Forms::Button *btnRemove;
				System::Windows::Forms::Button *btnClear;
				System::Windows::Forms::ToolTip *toolTip1;
				System::Windows::Forms::DataGridViewCheckBoxColumn *cmnCheck;
				System::Windows::Forms::DataGridViewTextBoxColumn *Column1;
				System::Windows::Forms::DataGridViewTextBoxColumn *cmnCustom;
			};
		}
	}
}
