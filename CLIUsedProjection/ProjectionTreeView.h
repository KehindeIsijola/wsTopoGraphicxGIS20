//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { ref class CoordinateSystemSelectedDelegate; } } }
namespace MapWindow { namespace Controls { namespace Projections { ref class GeographicCSSelectedDelegate; } } }
namespace MapWindow { namespace Controls { namespace Projections { ref class ProjectedCSSelectedDelegate; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace System;
			using namespace System::Collections::Generic;
			using namespace System::Linq;
			using namespace System::Text;
			using namespace System::Windows::Forms;
			using namespace System::Data;
			using namespace System::Data::OleDb;
			using namespace System::Collections;
			using namespace System::Drawing;
			using namespace System::IO;
			using namespace System::ComponentModel;

			#pragma region Subclasses
			/// <summary>
			/// Holds coordinates of bounding box for selected coordinate system
			/// </summary>
			public value class BoundingBox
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
			};
			#pragma endregion

			/// <summary>
			/// A class derived from TreeView, which shows the list of projection of EPSG projection database
			/// </summary>
			[ToolboxItem(true)]
			[ToolboxBitmap(TreeView::typeid)]
			public ref class ProjectionTreeView : TreeView
			{
				#pragma region Declarations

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
				ProjectionDatabase ^m_database = nullptr;

				// icons of the image list
				static constexpr int ICON_FOLDER = 0;
				static constexpr int ICON_FOLDER_OPEN = 1;
				static constexpr int ICON_GLOBE = 2;
				static constexpr int ICON_MAP = 3;
				static constexpr int ICON_PLUS = 4;
				static constexpr int ICON_MINUS = 5;

				String ^SCOPE_NOT_RECOMMENDED = "Not recommended.";

				// GCS that should be classified by type (by default the option is off, to ensure performance)
				Hashtable ^m_dctLocalWithClassification = nullptr;

				// USA GCS that should be classified by state (NAD)
				Hashtable ^m_dctUsaStates = nullptr;

				// sets behavior of the set extents tool
				SelectionMode m_selectionMode = SelectionMode::Intersection;

				// notifies about double click event to suppress collasing/expanding of nodes
				bool m_doubleClickWasDone = false;

				// the tab page of properties window that was opened last time
				int m_propertiesTab = 0;

				// context menu for nodes
				ContextMenuStrip ^m_contextMenu = nullptr;

				// Reference to MapWindow to load the list of favorite projections
				MapWindow::Interfaces::IMapWin ^m_mapWin = nullptr;

				// preserving selected node when context menu is showing
				TreeNode ^m_selectedNode = nullptr;

				// top nodes keys
				literal String ^NODE_UNSPECIFIED_DATUMS = "Unspecified datums";
				literal String ^NODE_WORLD = "WORLD";
				literal String ^NODE_FAVORITE = "Favorite";
				literal String ^NODE_GEOGRAPHICAL = "Geographical";
				IContainer ^components;
				literal String ^NODE_PROJECTED = "Projected";

				#pragma endregion

				#pragma region Constructor

				/// <summary>
				/// Creates a new isntance of ProjectionTreeView class
				/// </summary>
			public:
				ProjectionTreeView();

				/// <summary>
				/// Sets event handling for the control
				/// </summary>
			private:
				void SetEventHandlers();

				/// <summary>
				/// Creates image list associated with tree view
				/// </summary>
				ImageList ^CreateImageList();
				#pragma endregion

				#pragma region Initialization

				/// <summary>
				/// Initializes by the pass to the executable file. \Projection folder is assumed.
				/// </summary>
			public:
				bool InitializeByExePath(String ^executablePath, MapWindow::Interfaces::IMapWin ^mapWin);

				/// <summary>
				/// Initializes tree view
				/// </summary>
				/// <param name="databaseName">The name of MS Access database with projections</param>
				/// <returns></returns>
				bool Initialize(String ^databaseName, MapWindow::Interfaces::IMapWin ^mapWin);

				/// <summary>
				/// Initilizes tree view with the existing in-memory version of database
				/// </summary>
				bool Initialize(ProjectionDatabase ^database, MapWindow::Interfaces::IMapWin ^mapWin);
				#pragma endregion

				#pragma region Context Menu
				// Context menu commands
			private:
				literal String ^CONTEXT_ADD_TO_FAVORITE = "Add to Favorite";
				literal String ^CONTEXT_REMOVE_FROM_FAVORITE = "Remove from Favorite";
				literal String ^CONTEXT_SHOW_PROPERTIES = "Properties";
				literal String ^CONTEXT_NODE_EXPAND = "Node Expand";
				literal String ^CONTEXT_NODE_COLLAPSE = "Node Collapse";

				/// <summary>
				/// Creates a context menu associated with nodes
				/// </summary>
				void CreateContextMenu();

				/// <summary>
				/// Showing context menu;
				/// </summary>
				void ProjectionTreeView_NodeMouseClick(Object ^sender, TreeNodeMouseClickEventArgs ^e);

				/// <summary>
				/// Executes context menu commands
				/// </summary>
				void m_contextMenu_ItemClicked(Object ^sender, ToolStripItemClickedEventArgs ^e);
				#pragma endregion

				#pragma region Favorite
				/// <summary>
				/// Removes coordinate system from favorite list
				/// </summary>
				void RemoveFromFavorite(CoordinateSystem ^cs);

				/// <summary>
				/// Adds projection to the favorite list
				/// </summary>
				void AddProjectionToFavorite(CoordinateSystem ^cs);

				/// <summary>
				/// Adds nodes with favorite projections
				/// </summary>
				void UpdateFavoriteList();
				#pragma endregion

				#pragma region Properties
				/// <summary>
				/// Gets the underlying projection database 
				/// </summary>
			public:
				property ProjectionDatabase ^Database
				{
					ProjectionDatabase ^get();
				}

				/// <summary>
				/// Gets the selected item in tree view, only coordinate systems will be returned
				/// </summary>
				property CoordinateSystem ^SelectedCoordinateSystem
				{
					CoordinateSystem ^get();
				}

				/// <summary>
				/// Returns geoprojection initialized with selected coordinate system
				/// </summary>
				property MapWinGIS::GeoProjection ^SelectedProjection
				{
					MapWinGIS::GeoProjection ^get();
				}

				/// <summary>
				/// Returns list of regions
				/// </summary>
				property List<GeographicCS^> ^CoordinateSystems
				{
					List<GeographicCS^> ^get();
				}

				/// <summary>
				/// Returns list of regions
				/// </summary>
				property List<ProjectedCS^> ^Projections
				{
					List<ProjectedCS^> ^get();
				}
				#pragma endregion

				#pragma region Tree view filling
				/// <summary>
				/// Fills treeview with all CS from list
				/// </summary>
				bool RefreshList();

				/// <summary>
				/// Fills treeview with all CS from list
				/// </summary>
				/// <param name="gcsCount">Number of geographic CS found</param>
				/// <param name="projCount">Number of projected CS found</param>
				bool RefreshList([System::Runtime::InteropServices::Out] int %gcsCount, [System::Runtime::InteropServices::Out] int %projCount);

				/// <summary>
				/// Fills treeview with CS which fall into specified bounds
				/// </summary>
				bool RefreshList(BoundingBox extents, [System::Runtime::InteropServices::Out] int %gcsCount, [System::Runtime::InteropServices::Out] int %projCount);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
				private:
					Object ^AnonymousMethod20(Object ^r);
                    
					void AnonymousMethod21(Object ^cn);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
					Object ^AnonymousMethod22(Object ^c);
                    
					void AnonymousMethod32(Object ^cs);
                    
					void AnonymousMethod23(Object ^cs);
                    
					void AnonymousMethod24(Object ^gcs);
                    
					void AnonymousMethod25(Object ^cs);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
					Object ^AnonymousMethod26(Object ^cs);
                    
					void AnonymousMethod27(Object ^cs);
                    
					void AnonymousMethod28(Object ^cs);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
					Object ^AnonymousMethod29(Object ^cs);
                    
					void AnonymousMethod30(Object ^cs);
                    
					void AnonymousMethod31(Object ^cs);

				/// <summary>
				/// Adding projections for a gcs node
				/// </summary>
				/// <param name="parentNode"></param>
				/// <param name="gcs"></param>
				/// <param name="projections"></param>
				void AddProjections(TreeNode ^parentNode, GeographicCS ^gcs, IEnumerable<ProjectedCS^> ^projections);
                    
					void AnonymousMethod33(Object ^cs);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
					Object ^AnonymousMethod34(Object ^t);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
					Object ^AnonymousMethod35(Object ^cs);
                    
					//C# TO C++ CONVERTER TODO TASK: The return type of this anonymous method could not be determined by C# to C++ Converter:
					Object ^AnonymousMethod36(Object ^c);
                    
					void AnonymousMethod37(Object ^c);
                    
					void AnonymousMethod38(Object ^c);
				#pragma endregion

				#pragma region Tree view events

				/// <summary>
				/// Event fired when user selects a node with coordinate system
				/// </summary>
			public:
				event CoordinateSystemSelectedDelegate ^CoordinateSystemSelected;

				/// <summary>
				/// A delegate for CoordinateSystemSelected event
				/// </summary>
				/// <param name="cs">Reference to the selected territory (country or coordinate system)</param>
				delegate void CoordinateSystemSelectedDelegate(Territory ^cs);
			internal:
				void FireCoordinateSystemSelected(Territory ^cs);

				/// <summary>
				/// Event fired when user selects a node with geographic CS
				/// </summary>
			public:
				event GeographicCSSelectedDelegate ^GeographicCSSelected;

				/// <summary>
				/// A delegate for FireGeographicCSSelected event
				/// </summary>
				/// <param name="gcs">Reference to the selected geographical coordinate system</param>
				delegate void GeographicCSSelectedDelegate(GeographicCS ^gcs);
			internal:
				void FireGeographicCSSelected(GeographicCS ^gcs);

				/// <summary>
				/// Event fired when user selects a node with projected CS
				/// </summary>
			public:
				event ProjectedCSSelectedDelegate ^ProjectedCSSelected;

				/// <summary>
				/// A delegate for ProjectedCSSelected event
				/// </summary>
				/// <param name="pcs">Reference to the selected projected coordinate system</param>
				delegate void ProjectedCSSelectedDelegate(ProjectedCS ^pcs);
			internal:
				void FireProjectedCSSelected(ProjectedCS ^pcs);

				/// <summary>
				/// Fires selection event for coordinate systems
				/// </summary>
			private:
				void ProjectionTreeView_AfterSelect(Object ^sender, TreeViewEventArgs ^e);


				/// <summary>
				/// Changes the icons for the folder
				/// </summary>
				void ProjectionTreeView_BeforeExpand(Object ^sender, TreeViewCancelEventArgs ^e);

				/// <summary>
				/// Changes the icons for the folder
				/// </summary>
				void ProjectionTreeView_BeforeCollapse(Object ^sender, TreeViewCancelEventArgs ^e);
				#pragma endregion

				#pragma region Utilities

				/// <summary>
				/// Opens all nodes to show GCS
				/// </summary>
				void ShowGCS(TreeNode ^node);

				/// <summary>
				/// Browses through list of CS and marks them as active or not active depending on their bounds
				/// </summary>
				void ApplyExtents(BoundingBox extents, int %gcsCount, int %projCount);

				/// <summary>
				/// Checks whether coordinate system is located within specified extents (taking into account SelectionMode)
				/// </summary>
				bool WithinExtents(BoundingBox extents, Territory ^cs);

				/// <summary>
				/// Recusive function which removes all empty folders childs of given node
				/// </summary>
				/// <param name="node"></param>
				void RemoveEmptyChilds(TreeNode ^node);
				#pragma endregion

				/// <summary>
				/// Suppresses standard double click behavior - expanding/collapsing
				/// </summary>
				/// <param name="m"></param>
			protected:
				virtual void DefWndProc(Message %m) override;

				/// <summary>
				/// Shows projection view for selected projection
				/// </summary>
			private:
				void ProjectionTreeView_NodeMouseDoubleClick(Object ^sender, TreeNodeMouseClickEventArgs ^e);

				/// <summary>
				/// Shows properties for projection with given code
				/// </summary>
				/// <param name="Code"></param>
			public:
				void ShowProjectionProperties(int Code);

				/// <summary>
				/// Shows property window for projection
				/// </summary>
			private:
				void ShowProjectionProperties(CoordinateSystem ^proj);

				/// <summary>
				/// Selects node with the given EPSG code
				/// </summary>
				/// <returns></returns>
			public:
				void SelectNodeByCode(int code);

			private:
				void Seek(TreeNodeCollection ^nodes, int code, TreeNodeCollection ^results);

				void InitializeComponent();
			};
		}
	}
}