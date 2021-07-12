// --------------------------------------------------------------------------------------------------------------------
// <copyright file="AppConfig.cs" company="MapWindow OSS Team - www.mapwindow.org">
//   MapWindow OSS Team - 2015
// </copyright>
// <summary>
//   Defines the AppConfig type.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

using System;
using System.Collections.Generic;
using System.Diagnostics.CodeAnalysis;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Printing;
using System.Runtime.Serialization;
using System.Windows.Forms;

namespace kicDxfWriter
{
    [DataContract(Name = "Settings")]
    public class AppConfig
    {
     //   private List<Guid> _applicationPlugins;
     //   private List<int> _favoriteProjections;
        private List<string> _recentProjects;

        public AppConfig()
        {
            SetDefaults();
        }

        public static AppConfig Instance { get; internal set; }

        [DataMember]
        public bool FirstRun { get; set; }

        public bool LocalDocumentation { get; set; }
        [DataMember]
        public DateTime UpdaterLastChecked { get; set; }

        [DataMember]
        public bool UpdaterIsDownloading { get; set; }

        [DataMember]
        public bool UpdaterHasNewInstaller { get; set; }

        [DataMember]
        public string UpdaterInstallername { get; set; }
        [DataMember]
        public bool UpdaterCheckNewVersion { get; set; }


        //      [DataMember]
        public List<string> RecentProjects
        {
            get { return _recentProjects ?? (_recentProjects = new List<string>()); }
            set { _recentProjects = value; }
        }



        public void SetDefaults()
        {
            FirstRun = true;
            LocalDocumentation = false;
        }

        [OnDeserializing]
        private void OnDeserializing(StreamingContext context)
        {
            SetDefaults();
        }
    }
}