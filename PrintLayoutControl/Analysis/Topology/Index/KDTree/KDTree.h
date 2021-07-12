#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace KDTree { ref class KdNode; } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the the original author of the file, which is an adaptation of the Java KDTree library implemented by Levy 
// and Heckel. This simplified version is written by Marco A. Alvarez
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the KDTreeDll
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford, shortly after 
// Allen Anselmo first added it to MapWinGeoProc in August 2008.  
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{
				/// <summary>
				/// This is an adaptation of the Java KDTree library implemented by Levy 
				/// and Heckel. This simplified version is written by Marco A. Alvarez
				/// 
				/// KDTree is a class supporting KD-tree insertion, deletion, equality
				/// search, range search, and nearest neighbor(s) using double-precision
				/// floating-point keys.  Splitting dimension is chosen naively, by
				/// depth modulo K.  Semantics are as follows:
				/// 
				///  Two different keys containing identical numbers should retrieve the 
				///      same value from a given KD-tree.  Therefore keys are cloned when a 
				///      node is inserted.
				/// 
				///  As with Hashtables, values inserted into a KD-tree are <I>not</I>
				///      cloned.  Modifying a value between insertion and retrieval will
				///      therefore modify the value stored in the tree.
				/// 
				/// 
				/// @author Simon Levy, Bjoern Heckel
				/// Translation by Marco A. Alvarez
				/// Adapted by Ted Dunsford to better suite the dot net framework by
				/// changing comments to work in intellisense and extending some of the
				/// basic objects to work more tightly with MapWindow.
				/// </summary>
				public ref class KDTree
				{

					#pragma region Private Variables

					// K = number of dimensions
				private:
					int _k = 0;

					// root of KD-tree
					KdNode ^_root;

					// count of nodes
					int _count = 0;

					#pragma endregion

					#pragma region Constructors

					/// <summary>
					/// Creates a new tree with the specified number of dimensions.
					/// </summary>
					/// <param name="k">An integer value specifying how many ordinates each key should have.</param>
				public:
					KDTree(int k);

					#pragma endregion

					#pragma region Methods


					/// <summary>
					/// Insert a node into the KD-tree. 
					/// </summary>
					/// <param name="key">The array of double valued keys marking the position to insert this object into the tree</param>
					/// <param name="value">The object value to insert into the tree</param>
					/// <exception cref="KeySizeException"> if key.length mismatches the dimension of the tree (K)</exception>
					/// <exception cref="KeyDuplicateException"> if the key already exists in the tree</exception>
					/// <remarks>
					/// Uses algorithm translated from 352.ins.c of
					///   &#064;Book{GonnetBaezaYates1991,                                   
					///   author =    {G.H. Gonnet and R. Baeza-Yates},
					///   title =     {Handbook of Algorithms and Data Structures},
					///   publisher = {Addison-Wesley},
					///   year =      {1991}
					/// </remarks>
					void Insert(array<double> ^key, Object ^value);

					/// <summary>
					/// Find the KD-tree node whose key is identical to the specified key.
					/// This uses the algorithm translated from 352.srch.c of Connet and Baeza-Yates.
					/// </summary>
					/// <param name="key">The key identifying the node to search for</param>
					/// <returns>An object that is the node with a matching key, or null if no key was found.</returns>
					/// <exception cref="KeySizeException"> if key.length mismatches the dimension of the tree (K)</exception>
					Object ^Search(array<double> ^key);

					/// <summary>
					/// Deletes a node from the KD-tree.  Instead of actually deleting the node and
					/// rebuilding the tree, it marks the node as deleted.  Hence, it is up to the
					/// caller to rebuild the tree as needed for efficiency.
					/// </summary>
					/// <param name="key">The key to use to identify the node to delete</param>
					/// <exception cref="KeySizeException"> if key.length mismatches the dimension of the tree (K)</exception>
					/// <exception cref="KeyMissingException"> if the key was not found in the tree</exception>
					void Delete(array<double> ^key);

					/// <summary>
					/// Find KD-tree node whose key is nearest neighbor to key.
					/// Implements the Nearest Neighbor algorithm (Table 6.4) of
					/// </summary>
					/// <param name="key">key for KD-tree node</param>
					/// <returns>object at node nearest to key, or null on failure</returns>
					/// <exception cref="KeySizeException"> if key.length mismatches the dimensions of the tree (K)</exception>
					/// <remarks>
					///  &#064;techreport{AndrewMooreNearestNeighbor,
					///    author  = {Andrew Moore},
					///    title   = {An introductory tutorial on kd-trees},
					///    institution = {Robotics Institute, Carnegie Mellon University},
					///    year    = {1991},
					///    number  = {Technical Report No. 209, Computer Laboratory, 
					///               University of Cambridge},
					///    address = {Pittsburgh, PA}
					/// </remarks>
					Object ^Nearest(array<double> ^key);

					/// <summary>
					/// Find KD-tree nodes whose keys are <I>n</I> nearest neighbors to
					/// key. Uses algorithm above.  Neighbors are returned in ascending
					/// order of distance to key. 
					/// </summary>
					/// <param name="key">key for KD-tree node</param>
					/// <param name="numNeighbors">The Integer showing how many neighbors to find</param>
					/// <returns>An array of objects at the node nearest to the key</returns>
					/// <exception cref="KeySizeException">Mismatch if key length doesn't match the dimension for the tree</exception>
					/// <exception cref="NeighborsOutOfRangeException">if <I>n</I> is negative or exceeds tree size </exception>
					array<Object^> ^Nearest(array<double> ^key, int numNeighbors);

					/// <summary>
					/// Reverses the conventional nearest neighbor in order to obtain the furthest neighbor instead.
					/// </summary>
					/// <param name="key">The key for the KD-tree node</param>
					/// <returns>The object that corresponds to the furthest object</returns>
					Object ^Farthest(array<double> ^key);


					/// <summary>
					/// Find KD-tree nodes whose keys are <I>n</I> farthest neighbors from
					/// key.  Neighbors are returned in descending order of distance to key. 
					/// </summary>
					/// <param name="key">key for KD-tree node</param>
					/// <param name="numNeighbors">The Integer showing how many neighbors to find</param>
					/// <returns>An array of objects at the node nearest to the key</returns>
					/// <exception cref="KeySizeException">Mismatch if key length doesn't match the dimension for the tree</exception>
					/// <exception cref="NeighborsOutOfRangeException">if <I>n</I> is negative or exceeds tree size </exception>
					array<Object^> ^Farthest(array<double> ^key, int numNeighbors);

					/// <summary>
					/// Search a range in the KD-tree.
					/// </summary>
					/// <param name="lowKey">The lower bound in all ordinates for keys</param>
					/// <param name="highKey">Teh upper bound in all ordinates for keys</param>
					/// <returns>An array of objects whose keys fall in range [lowk,uppk]</returns>
					/// <remarks> Range search in a KD-tree.  Uses algorithm translated from 352.range.c of Gonnet and Baeza-Yates.</remarks>
					/// <exception cref="KeySizeException">Mismatch of the specified parameters compared with the tree or each other.</exception>
					array<Object^> ^SearchRange(array<double> ^lowKey, array<double> ^highKey);

					/// <summary>
					/// Converts the value to a string
					/// </summary>
					/// <returns>A string</returns>
					virtual String ^ToString() override;

					#pragma endregion

					#pragma region Properties

					/// <summary>
					/// Gets the number of members in this tree.
					/// </summary>
					property int Count
					{
						int get();
					}

					/// <summary>
					/// Gets the actual number of dimensions for this tree.
					/// </summary>
					property int K
					{
						int get();
					}

					#pragma endregion


				};

			}
		}
	}
}
