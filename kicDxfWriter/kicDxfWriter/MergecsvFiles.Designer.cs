namespace kicDxfWriter
{
    partial class MergecsvFiles
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.btnFile1 = new System.Windows.Forms.Button();
            this._textBoxFile1 = new System.Windows.Forms.TextBox();
            this.groupBox2 = new System.Windows.Forms.GroupBox();
            this.btnFile2 = new System.Windows.Forms.Button();
            this._textBoxFile2 = new System.Windows.Forms.TextBox();
            this.groupBox3 = new System.Windows.Forms.GroupBox();
            this.btnMergedFile = new System.Windows.Forms.Button();
            this._textBoxMergedFile = new System.Windows.Forms.TextBox();
            this.btnOk = new System.Windows.Forms.Button();
            this.btnCancel = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            this.groupBox2.SuspendLayout();
            this.groupBox3.SuspendLayout();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.btnFile1);
            this.groupBox1.Controls.Add(this._textBoxFile1);
            this.groupBox1.Location = new System.Drawing.Point(66, 31);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(607, 84);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "First File Path";
            // 
            // btnFile1
            // 
            this.btnFile1.Location = new System.Drawing.Point(533, 58);
            this.btnFile1.Name = "btnFile1";
            this.btnFile1.Size = new System.Drawing.Size(75, 23);
            this.btnFile1.TabIndex = 1;
            this.btnFile1.Text = "Browse...";
            this.btnFile1.UseVisualStyleBackColor = true;
            this.btnFile1.Click += new System.EventHandler(this.BtnFile1_Click);
            // 
            // textBoxFile1
            // 
            this._textBoxFile1.Location = new System.Drawing.Point(26, 33);
            this._textBoxFile1.Name = "textBoxFile1";
            this._textBoxFile1.Size = new System.Drawing.Size(508, 20);
            this._textBoxFile1.TabIndex = 0;
            this._textBoxFile1.Text = "Enter first file";
            // 
            // groupBox2
            // 
            this.groupBox2.Controls.Add(this.btnFile2);
            this.groupBox2.Controls.Add(this._textBoxFile2);
            this.groupBox2.Location = new System.Drawing.Point(66, 136);
            this.groupBox2.Name = "groupBox2";
            this.groupBox2.Size = new System.Drawing.Size(607, 85);
            this.groupBox2.TabIndex = 1;
            this.groupBox2.TabStop = false;
            this.groupBox2.Text = "Secong File Path";
            // 
            // btnFile2
            // 
            this.btnFile2.Location = new System.Drawing.Point(533, 39);
            this.btnFile2.Name = "btnFile2";
            this.btnFile2.Size = new System.Drawing.Size(75, 23);
            this.btnFile2.TabIndex = 1;
            this.btnFile2.Text = "Browse...";
            this.btnFile2.UseVisualStyleBackColor = true;
            this.btnFile2.Click += new System.EventHandler(this.BtnFile2_Click);
            // 
            // textBoxFile2
            // 
            this._textBoxFile2.Location = new System.Drawing.Point(26, 12);
            this._textBoxFile2.Name = "textBoxFile2";
            this._textBoxFile2.Size = new System.Drawing.Size(508, 20);
            this._textBoxFile2.TabIndex = 0;
            this._textBoxFile2.Text = "Enter second file";
            // 
            // groupBox3
            // 
            this.groupBox3.Controls.Add(this.btnMergedFile);
            this.groupBox3.Controls.Add(this._textBoxMergedFile);
            this.groupBox3.Location = new System.Drawing.Point(66, 251);
            this.groupBox3.Name = "groupBox3";
            this.groupBox3.Size = new System.Drawing.Size(607, 88);
            this.groupBox3.TabIndex = 2;
            this.groupBox3.TabStop = false;
            this.groupBox3.Text = "Merged File Path";
            // 
            // btnMergedFile
            // 
            this.btnMergedFile.Location = new System.Drawing.Point(533, 47);
            this.btnMergedFile.Name = "btnMergedFile";
            this.btnMergedFile.Size = new System.Drawing.Size(75, 23);
            this.btnMergedFile.TabIndex = 1;
            this.btnMergedFile.Text = "Browse...";
            this.btnMergedFile.UseVisualStyleBackColor = true;
            this.btnMergedFile.Click += new System.EventHandler(this.BtnMergedFile_Click);
            // 
            // textBoxMergedFile
            // 
            this._textBoxMergedFile.Location = new System.Drawing.Point(26, 20);
            this._textBoxMergedFile.Name = "textBoxMergedFile";
            this._textBoxMergedFile.Size = new System.Drawing.Size(508, 20);
            this._textBoxMergedFile.TabIndex = 0;
            this._textBoxMergedFile.Text = "Enter Merged file";
            // 
            // btnOk
            // 
            this.btnOk.Location = new System.Drawing.Point(486, 367);
            this.btnOk.Name = "btnOk";
            this.btnOk.Size = new System.Drawing.Size(75, 23);
            this.btnOk.TabIndex = 4;
            this.btnOk.Text = "Ok";
            this.btnOk.UseVisualStyleBackColor = true;
            this.btnOk.Click += new System.EventHandler(this.BtnOk_Click);
            // 
            // btnCancel
            // 
            this.btnCancel.Location = new System.Drawing.Point(599, 367);
            this.btnCancel.Name = "btnCancel";
            this.btnCancel.Size = new System.Drawing.Size(75, 23);
            this.btnCancel.TabIndex = 3;
            this.btnCancel.Text = "Cancel";
            this.btnCancel.UseVisualStyleBackColor = true;
            this.btnCancel.Click += new System.EventHandler(this.BtnCancel_Click);
            // 
            // MergecsvFiles
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(800, 402);
            this.Controls.Add(this.btnOk);
            this.Controls.Add(this.btnCancel);
            this.Controls.Add(this.groupBox3);
            this.Controls.Add(this.groupBox2);
            this.Controls.Add(this.groupBox1);
            this.Name = "MergecsvFiles";
            this.Text = "MergecsvFiles";
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.groupBox2.ResumeLayout(false);
            this.groupBox2.PerformLayout();
            this.groupBox3.ResumeLayout(false);
            this.groupBox3.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.Button btnFile1;
        public System.Windows.Forms.TextBox _textBoxFile1;
        private System.Windows.Forms.GroupBox groupBox2;
        private System.Windows.Forms.Button btnFile2;
        public System.Windows.Forms.TextBox _textBoxFile2;
        private System.Windows.Forms.GroupBox groupBox3;
        private System.Windows.Forms.Button btnMergedFile;
        public System.Windows.Forms.TextBox _textBoxMergedFile;
        private System.Windows.Forms.Button btnOk;
        private System.Windows.Forms.Button btnCancel;
    }
}