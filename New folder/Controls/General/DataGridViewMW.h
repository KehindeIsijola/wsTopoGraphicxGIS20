#pragma once

#include <vector>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace General { class DrawingOptions; } } }

// ----------------------------------------------------------------------------
// MapWindow.Controls.Projections: Data grid view with some commonly used options
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace General
		{
			using namespace MapWinGIS;



			/// <summary>
			/// Data grid view with some commonly used options
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.ComponentModel.ToolboxItem(true)][ToolboxBitmap(typeof(DataGridView))] public class DataGridViewMW : DataGridView
			class DataGridViewMW : public DataGridView
			{
				/// shapedrawing options associated with rows
			private:
				std::vector<DrawingOptions*> m_shapeOptions;

				// the index of column to be treated as shapefile drawing one
				int m_shapeDrawingColumn = -1;

		//		#region Initialization
				/// <summary>
				/// Creates new instance of DataGridViewMW class
				/// </summary>
			public:
				DataGridViewMW();

				/// <summary>
				/// Designer generated code
				/// </summary>
			private:
				void InitializeComponent();
		//		#endregion

		//		#region Common Behavior
				/// <summary>
				/// Draws the focus rectangle
				/// </summary>
				void DataGridViewMW_CellPainting(std::any sender, System::Windows::Forms::DataGridViewCellPaintingEventArgs *e);

				/// <summary>
				/// Committing changes of the checkbox state immediately, CellValueChanged event won't be triggered otherwise
				/// </summary>
				void DataGridViewMW_CurrentCellChanged(std::any sender, EventArgs *e);
		//		#endregion

		//		#region Shapefile Drawing
				/// <summary>
				/// Returns drawing options associated with specified row
				/// </summary>
				/// <returns>Reference to the instance of ShapeDrawingOptions class or null on failure</returns>
			public:
				DrawingOptions *get_ShapefileDrawingOptions(int rowIndex);

				/// <summary>
				/// Sets drawing options for particular row in data grid view
				/// </summary>
				/// <param name="rowIndex">Row index to set options for</param>
				/// <param name="options">Set of options</param>
				bool set_ShapefileDrawingOptions(int rowIndex, DrawingOptions *options);

				/// <summary>
				/// Checks synchronization between shapefile darwing options and rows
				/// </summary>
				/// <returns></returns>
			private:
				bool CheckSynchronization();

				/// <summary>
				/// Gets or sets th index if column to treat as shapefile drawing column
				/// This column should have DataGridViewImageColumn type set in client code
				/// </summary>
			public:
				int getShapefileDrawingColumn() const;
				void setShapefileDrawingColumn(int value);

				/// <summary>
				/// Updating the size of custom list
				/// </summary>
			private:
				void DataGridViewMW_RowsAdded(std::any sender, DataGridViewRowsAddedEventArgs *e);

				/// <summary>
				/// Updating the size of custom list
				/// </summary>
				void DataGridViewMW_RowsRemoved(std::any sender, DataGridViewRowsRemovedEventArgs *e);

				/// <summary>
				/// Draws shapefile preview in shapefile drawing column
				/// </summary>
				void DataGridViewMW_CellFormatting(std::any sender, DataGridViewCellFormattingEventArgs *e);
		//		#endregion
			};

			/// <summary>
			/// Utility strucutre to hold drawing options with type
			/// </summary>
			class DrawingOptions
			{
			public:
				ShapeDrawingOptions *Options;
				MapWinGIS::ShpfileType *Type;

				virtual ~DrawingOptions()
				{
					delete Options;
					delete Type;
				}

				DrawingOptions(ShapeDrawingOptions *options, ShpfileType *type);
			};
		}
	}
}
