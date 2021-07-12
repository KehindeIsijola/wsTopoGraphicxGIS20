#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionDatabase; } } }
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class CoordinateSystem; } } }
namespace MapWindow { namespace Controls { namespace Projections { class GeographicCS; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectedCS; } } }
namespace MapWindow { namespace Controls { namespace Projections { class Territory; } } }

// ----------------------------------------------------------------------------
// MapWindow.Controls.Projections: store controls to work with EPSG projections
// database
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

		//	#region Subclasses
			/// <summary>
			/// Holds coordinates of bounding box for selected coordinate system
			/// </summary>
			class BoundingBox
			{
				/// <summary>
				/// Minimal value by X axis
				/// </summary>
			public:
				double xMin = 0;

				/// <summary>
				/// Maximum value by X axis
				/// </summary>
				double xMax = 0;

				/// <summary>
				/// Minimal value by Y axis
				/// </summary>
				double yMin = 0;

				/// <summary>
				/// Maximumm value by Y axis
				/// </summary>
				double yMax = 0;

				/// <summary>
				/// Creates a new instance of BoundingBox class with specified bounds
				/// </summary>
				/// <param name="minX"></param>
				/// <param name="maxX"></param>
				/// <param name="minY"></param>
				/// <param name="maxY"></param>
				BoundingBox(double minX, double maxX, double minY, double maxY);

				BoundingBox() = default;
			};
		//	#endregion

			/// <summary>
			/// A class derived from TreeView, which shows the list of projection of EPSG projection database
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [ToolboxItem(true)][ToolboxBitmap(typeof(TreeView))] public class ProjectionTreeView : TreeView
			class ProjectionTreeView : public TreeView
			{
		//		#region Declarations

				/// <summary>
				/// Selection mode for set extents operation
				/// </summary>
			public:
				enum class SelectionMode
				{
					/// <summary>
					/// Selects those objects that are completely within extents
					/// </summary>
					Include = 0,

					/// <summary>
					/// Selects those objects that are completely within bounding box or intersects it
					/// </summary>
					Intersection = 1,

					/// <summary>
					/// Selects those objects that completely covers specified extents
					/// </summary>
					IsIncluded = 2,
				};

				// database to take data from
			private:
				ProjectionDatabase *m_database = nullptr;

				// icons of the image list
				static constexpr int ICON_FOLDER = 0;
				static constexpr int ICON_FOLDER_OPEN = 1;
				static constexpr int ICON_GLOBE = 2;
				static constexpr int ICON_MAP = 3;
				static constexpr int ICON_PLUS = 4;
				static constexpr int ICON_MINUS = 5;

				std::wstring SCOPE_NOT_RECOMMENDED = L"Not recommended.";

				// GCS that should be classified by type (by default the option is off, to ensure performance)
				Hashtable *m_dctLocalWithClassification = nullptr;

				// USA GCS that should be classified by state (NAD)
				Hashtable *m_dctUsaStates = nullptr;

				// sets behavior of the set extents tool
				SelectionMode m_selectionMode = SelectionMode::Intersection;

				// notifies about double click event to suppress collasing/expanding of nodes
				bool m_doubleClickWasDone = false;

				// the tab page of properties window that was opened last time
				int m_propertiesTab = 0;

				// context menu for nodes
				ContextMenuStrip *m_contextMenu = nullptr;

				// Reference to MapWindow to load the list of favorite projections
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// preserving selected node when context menu is showing
				TreeNode *m_selectedNode = nullptr;

				// top nodes keys
				static const std::wstring NODE_UNSPECIFIED_DATUMS;
				static const std::wstring NODE_WORLD;
				static const std::wstring NODE_FAVORITE;
				static const std::wstring NODE_GEOGRAPHICAL;
				IContainer *components;
				static const std::wstring NODE_PROJECTED;

		//		#endregion

		//		#region Constructor

				/// <summary>
				/// Creates a new isntance of ProjectionTreeView class
				/// </summary>
			public:
				virtual ~ProjectionTreeView()
				{
					delete m_database;
					delete m_dctLocalWithClassification;
					delete m_dctUsaStates;
					delete m_contextMenu;
					delete m_mapWin;
					delete m_selectedNode;
					delete components;
				}

				ProjectionTreeView();

				/// <summary>
				/// Sets event handling for the control
				/// </summary>
			private:
				void SetEventHandlers();

				/// <summary>
				/// Creates image list associated with tree view
				/// </summary>
				ImageList *CreateImageList();
		//		#endregion

		//		#region Initialization

				/// <summary>
				/// Initializes by the pass to the executable file. \Projection folder is assumed.
				/// </summary>
			public:
				bool InitializeByExePath(const std::wstring &executablePath, MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Initializes tree view
				/// </summary>
				/// <param name="databaseName">The name of MS Access database with projections</param>
				/// <returns></returns>
				bool Initialize(const std::wstring &databaseName, MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Initilizes tree view with the existing in-memory version of database
				/// </summary>
				bool Initialize(ProjectionDatabase *database, MapWindow::Interfaces::IMapWin *mapWin);
		//		#endregion

		//		#region Context Menu
				// Context menu commands
			private:
				static const std::wstring CONTEXT_ADD_TO_FAVORITE;
				static const std::wstring CONTEXT_REMOVE_FROM_FAVORITE;
				static const std::wstring CONTEXT_SHOW_PROPERTIES;
				static const std::wstring CONTEXT_NODE_EXPAND;
				static const std::wstring CONTEXT_NODE_COLLAPSE;

				/// <summary>
				/// Creates a context menu associated with nodes
				/// </summary>
				void CreateContextMenu();

				/// <summary>
				/// Showing context menu;
				/// </summary>
				void ProjectionTreeView_NodeMouseClick(std::any sender, TreeNodeMouseClickEventArgs *e);

				/// <summary>
				/// Executes context menu commands
				/// </summary>
				void m_contextMenu_ItemClicked(std::any sender, ToolStripItemClickedEventArgs *e);
		//		#endregion

		//		#region Favorite
				/// <summary>
				/// Removes coordinate system from favorite list
				/// </summary>
				void RemoveFromFavorite(CoordinateSystem *cs);

				/// <summary>
				/// Adds projection to the favorite list
				/// </summary>
				void AddProjectionToFavorite(CoordinateSystem *cs);

				/// <summary>
				/// Adds nodes with favorite projections
				/// </summary>
				void UpdateFavoriteList();
		//		#endregion

		//		#region Properties
				/// <summary>
				/// Gets the underlying projection database 
				/// </summary>
			public:
				ProjectionDatabase *getDatabase() const;

				/// <summary>
				/// Gets the selected item in tree view, only coordinate systems will be returned
				/// </summary>
				CoordinateSystem *getSelectedCoordinateSystem() const;

				/// <summary>
				/// Returns geoprojection initialized with selected coordinate system
				/// </summary>
				MapWinGIS::GeoProjection *getSelectedProjection() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<GeographicCS*> getCoordinateSystems() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<ProjectedCS*> getProjections() const;
		//		#endregion

		//		#region Tree view filling
				/// <summary>
				/// Fills treeview with all CS from list
				/// </summary>
				bool RefreshList();

				/// <summary>
				/// Fills treeview with all CS from list
				/// </summary>
				/// <param name="gcsCount">Number of geographic CS found</param>
				/// <param name="projCount">Number of projected CS found</param>
				bool RefreshList(int &gcsCount, int &projCount);

				/// <summary>
				/// Fills treeview with CS which fall into specified bounds
				/// </summary>
				bool RefreshList(BoundingBox extents, int &gcsCount, int &projCount);

					// regional GCS
				private:
					var list1 = m_database->getGeographicCS().Where([&] (std::any cs)
					{
					return cs->Type == GeographicalCSType::Regional && cs::IsActive;
					})->OrderBy([&] (std::any cs)
					{
					cs->Name;
								});
					private *foreach(var gcs in *list1);

					// global GCS
					var list2 = m_database->getGeographicCS().Where([&] (std::any cs)
					{
									return cs->Type == GeographicalCSType::Global && cs::IsActive;
					})->OrderBy([&] (std::any cs)
					{
									cs->Name;
								});
					private *foreach(var gcs in *list2);

					this->RemoveEmptyChilds(nodeWorld);

					this->UpdateFavoriteList();

					return *true;
			};

				/// <summary>
				/// Adding projections for a gcs node
				/// </summary>
				/// <param name="parentNode"></param>
				/// <param name="gcs"></param>
				/// <param name="projections"></param>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void AddProjections(TreeNode parentNode, GeographicCS gcs, IEnumerable<ProjectedCS> projections)
		//		#endregion

		//		#region Tree view events

				/// <summary>
				/// Event fired when user selects a node with coordinate system
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//				public event CoordinateSystemSelectedDelegate CoordinateSystemSelected;

				/// <summary>
				/// A delegate for CoordinateSystemSelected event
				/// </summary>
				/// <param name="cs">Reference to the selected territory (country or coordinate system)</param>
				using CoordinateSystemSelectedDelegate = std::function<void (Territory *cs)>;
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				internal void FireCoordinateSystemSelected(Territory cs)

				/// <summary>
				/// Event fired when user selects a node with geographic CS
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//				public event GeographicCSSelectedDelegate GeographicCSSelected;

				/// <summary>
				/// A delegate for FireGeographicCSSelected event
				/// </summary>
				/// <param name="gcs">Reference to the selected geographical coordinate system</param>
				using GeographicCSSelectedDelegate = std::function<void (GeographicCS *gcs)>;
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				internal void FireGeographicCSSelected(GeographicCS gcs)

				/// <summary>
				/// Event fired when user selects a node with projected CS
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//				public event ProjectedCSSelectedDelegate ProjectedCSSelected;

				/// <summary>
				/// A delegate for ProjectedCSSelected event
				/// </summary>
				/// <param name="pcs">Reference to the selected projected coordinate system</param>
				using ProjectedCSSelectedDelegate = std::function<void (ProjectedCS *pcs)>;
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				internal void FireProjectedCSSelected(ProjectedCS pcs)

				/// <summary>
				/// Fires selection event for coordinate systems
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void ProjectionTreeView_AfterSelect(object sender, TreeViewEventArgs e)


				/// <summary>
				/// Changes the icons for the folder
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				void ProjectionTreeView_BeforeExpand(object sender, TreeViewCancelEventArgs e)

				/// <summary>
				/// Changes the icons for the folder
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				void ProjectionTreeView_BeforeCollapse(object sender, TreeViewCancelEventArgs e)
		//		#endregion

		//		#region Utilities

				/// <summary>
				/// Opens all nodes to show GCS
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void ShowGCS(TreeNode node)

				/// <summary>
				/// Browses through list of CS and marks them as active or not active depending on their bounds
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void ApplyExtents(BoundingBox extents, int gcsCount, int projCount)

				/// <summary>
				/// Checks whether coordinate system is located within specified extents (taking into account SelectionMode)
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private bool WithinExtents(BoundingBox extents, Territory cs)

				/// <summary>
				/// Recusive function which removes all empty folders childs of given node
				/// </summary>
				/// <param name="node"></param>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void RemoveEmptyChilds(TreeNode node)
		//		#endregion

				/// <summary>
				/// Suppresses standard double click behavior - expanding/collapsing
				/// </summary>
				/// <param name="m"></param>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				protected override void DefWndProc(Message m)

				/// <summary>
				/// Shows projection view for selected projection
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void ProjectionTreeView_NodeMouseDoubleClick(object sender, TreeNodeMouseClickEventArgs e)

				/// <summary>
				/// Shows properties for projection with given code
				/// </summary>
				/// <param name="Code"></param>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				public void ShowProjectionProperties(int Code)

				/// <summary>
				/// Shows property window for projection
				/// </summary>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void ShowProjectionProperties(CoordinateSystem proj)

				/// <summary>
				/// Selects node with the given EPSG code
				/// </summary>
				/// <returns></returns>
//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				public void SelectNodeByCode(int code)

//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void Seek(TreeNodeCollection nodes, int code, TreeNodeCollection results)

//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
				private void InitializeComponent()
		}
	}
}
}
