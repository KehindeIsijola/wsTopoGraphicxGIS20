using System;
using System.Runtime.InteropServices;
using GuidAttribute = System.Runtime.InteropServices.GuidAttribute;
//using Syncfusion.Windows.Forms.Tools;
//using Syncfusion.Drawing;

namespace ProjectionViewer
{
    /*
        [ComVisible(true)]
        [Guid("A1D169D2-33A7-4596-8CAD-11CF2268ADA3")]
        public interface IProjectionEventArgs
        {
            [DispId(1)]
            int epsgCode
            {
                get;
                set;
            }

            [DispId(2)]
            string WellKnownText
            {
                get;
                set;
            }

            [DispId(3)]
            bool IsLocalProjection
            {
                get;
                set;
            }

            [DispId(4)]
            string ProjectionName
            {
                get;
                set;
            }

        }

        [Guid("B865B945-6569-424A-B376-6ABFEF1DCB66")]
        [ClassInterface(ClassInterfaceType.None)]
        [ComVisible(true)]
        [ProgId("ProjectionEvent.Event")]
        public class ProjectionEventArgs : EventArgs, IProjectionEventArgs
        {
            public int epsgCode
            {
                get;
                set;
            }
            public string WellKnownText
            {
                get;
                set;
            }
            public bool IsLocalProjection
            {
                get;
                set;
            }

            public string ProjectionName
            {
                get;
                set;
            }

        }
        */
        /// <summary>
        /// 
        /// </summary>
    [ComVisible(true)]
    [Guid("FA5EA186-0506-47B8-92E1-5D3201F08062")]
    [InterfaceType(ComInterfaceType.InterfaceIsIDispatch)]
    public interface IProjectionView
    {
        //    event EventHandler<ProjectionEventArgs> OnProjectionSelected;
        /// <summary>
        /// 
        /// </summary>
        [DispId(1)]
        void ShowProjView();

        /// <summary>
        /// 
        /// </summary>
        [DispId(2)]
        int HWND
        {
            get;
            set;
        }

    }
    /// <summary>
    /// 
    /// </summary>
    [Guid("350233B6-FAB9-412E-83DD-709E5A9CDE9F")]
    [ClassInterface(ClassInterfaceType.None)]
    [ComVisible(true)]
    [ProgId("ProjectionViewLib.User")]
    public class ProjectionView : IProjectionView
    {


        /*
        static public event EventHandler<ProjectionEventArgs> ProjectionSelected;

        private readonly object objectLock = new Object();

        event EventHandler<ProjectionEventArgs> IProjectionView.OnProjectionSelected
        {
            add
            {
                lock (objectLock)
                {
                    ProjectionSelected += value;
                }
            }

            remove
            {
                lock (objectLock)
                {
                    ProjectionSelected -= value;
                }
            }
        }
        static public void OnProjectionSelected(object sender, ProjectionEventArgs e)
        {
            ProjectionSelected?.Invoke(sender, e);
        }
        */
        public int HWND
        {
            get;
            set;
        }


        public void ShowProjView()
        {
            ProjectionForm projform = new ProjectionForm()
            {
                hWnd = HWND
            };
            projform.Show();
        }

    }

}
