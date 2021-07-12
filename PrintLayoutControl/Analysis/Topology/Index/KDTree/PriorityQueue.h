#pragma once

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

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace KDTree
			{
				/// <summary>
				/// This class implements a PriorityQueue. This class
				/// is implemented in such a way that objects are added using an
				/// add function. The add function takes
				/// two parameters an object and a long.
				/// 
				/// The object represents an item in the queue, the long indicates
				/// its priority in the queue. The remove function in this class
				/// returns the object first in the queue and that object is removed
				/// from the queue permanently.
				/// 
				/// @author Simon Levy
				/// Translation by Marco A. Alvarez
				/// </summary>
				private ref class PriorityQueue
				{
					/**
					 * The maximum priority possible in this priority queue.
					 */
				private:
					double maxPriority = 1.79769e+30; //Double.MaxValue;

					/**
					 * This contains the list of objects in the queue.
					 */
					array<Object^> ^data;

					/**
					 * This contains the list of prioritys in the queue.
					 */
					array<double> ^value;

					/**
					 * Holds the number of elements currently in the queue.
					 */
					int count = 0;

					/**
					 * This holds the number elements this queue can have.
					 */
					int capacity = 0;

					/**
					 * Creates a new <code>PriorityQueue</code> object. The
					 * <code>PriorityQueue</code> object allows objects to be
					 * entered into the queue and to leave in the order of
					 * priority i.e the highest priority get's to leave first.
					 */
				public:
					PriorityQueue();

					/**
					 * Creates a new <code>PriorityQueue</code> object. The
					 * <code>PriorityQueue</code> object allows objects to
					 * be entered into the queue an to leave in the order of
					 * priority i.e the highest priority get's to leave first.
					 *
					 * @param capacity the initial capacity of the queue before
					 * a resize
					 */
					PriorityQueue(int capacity);

					/**
					 * Creates a new <code>PriorityQueue</code> object. The
					 * <code>PriorityQueue</code> object allows objects to
					 * be entered into the queue an to leave in the order of
					 * priority i.e the highest priority get's to leave first.
					 *
					 * @param capacity the initial capacity of the queue before
					 * a resize
					 * @param maxPriority is the maximum possible priority for
					 * an object
					 */
					PriorityQueue(int capacity, double maxPriority);

					/**
					 * This is an initializer for the object. It basically initializes
					 * an array of long called value to represent the prioritys of
					 * the objects, it also creates an array of objects to be used
					 * in parallel with the array of longs, to represent the objects
					 * entered, these can be used to sequence the data.
					 *
					 * @param size the initial capacity of the queue, it can be
					 * resized
					 */
				private:
					void init(int size);

					/**
					 * This function adds the given object into the <code>PriorityQueue</code>,
					 * its priority is the long priority. The way in which priority can be
					 * associated with the elements of the queue is by keeping the priority
					 * and the elements array entrys parallel.
					 *
					 * @param element is the object that is to be entered into this
					 * <code>PriorityQueue</code>
					 * @param priority this is the priority that the object holds in the
					 * <code>PriorityQueue</code>
					 */
				public:
					void add(Object ^element, double priority);

					/**
					 * Remove is a function to remove the element in the queue with the
					 * maximum priority. Once the element is removed then it can never be
					 * recovered from the queue with further calls. The lowest priority
					 * object will leave last.
					 *
					 * @return the object with the highest priority or if it's empty
					 * null
					 */
					Object ^remove();

					Object ^front();

					double getMaxPriority();

					/**
					 * Bubble down is used to put the element at subscript 'pos' into
					 * it's rightful place in the heap (i.e heap is another name
					 * for <code>PriorityQueue</code>). If the priority of an element
					 * at subscript 'pos' is less than it's children then it must
					 * be put under one of these children, i.e the ones with the
					 * maximum priority must come first.
					 *
					 * @param pos is the position within the arrays of the element
					 * and priority
					 */
				private:
					void bubbleDown(int pos);

					/**
					 * Bubble up is used to place an element relatively low in the
					 * queue to it's rightful place higher in the queue, but only
					 * if it's priority allows it to do so, similar to bubbleDown
					 * only in the other direction this swaps out its parents.
					 *
					 * @param pos the position in the arrays of the object
					 * to be bubbled up
					 */
					void bubbleUp(int pos);

					/**
					 * This ensures that there is enough space to keep adding elements
					 * to the priority queue. It is however advised to make the capacity
					 * of the queue large enough so that this will not be used as it is
					 * an expensive method. This will copy across from 0 as 'off' equals
					 * 0 is contains some important data.
					 */
					void expandCapacity();

					/**
					 * This method will empty the queue. This also helps garbage
					 * collection by releasing any reference it has to the elements
					 * in the queue. This starts from offset 1 as off equals 0
					 * for the elements array.
					 */
				public:
					void clear();

					/**
					 * The number of elements in the queue. The length
					 * indicates the number of elements that are currently
					 * in the queue.
					 *
					 * @return the number of elements in the queue
					 */
					int length();
				};
			}
		}
	}
}
