Public Class Form1

    Const ITERATIONS = 500000

    Private Sub Bt_Late_Click(sender As Object, e As EventArgs) Handles Bt_Late.Click
        Dim obj As Object
        Dim i As Long
        Dim Start As DateTime = DateTime.Now

        ' Создание объекта с указанным ProgId
        obj = CreateObject("Lb3AutoSvr.MyMath.1")
        txtOp3.Text = obj.Add(txtOp1.Text, txtOp2.Text)

        For i = 1 To ITERATIONS
            obj.Add(txtOp1.Text, txtOp2.Text)
        Next

        txtTime1.Text = (DateTime.Now - Start).TotalMilliseconds
    End Sub

    Private Sub Bt_vtbl_Click(sender As Object, e As EventArgs) Handles Bt_vtbl.Click
        Dim i As Long
        Dim obj As New Lb3AutoSvrLib.MyMath
        Dim Start As DateTime = DateTime.Now
        txtOp3.Text = obj.Add(txtOp1.Text, txtOp2.Text)

        For i = 1 To ITERATIONS
            obj.Add(txtOp1.Text, txtOp2.Text)
        Next

        txtTime3.Text = (DateTime.Now - Start).TotalMilliseconds
    End Sub

    Private Sub Bt_ID_Click(sender As Object, e As EventArgs) Handles Bt_ID.Click
        Dim obj As Lb3AutoSvrLib.MyMath
        Dim i As Long
        Dim Start As DateTime = DateTime.Now
        obj = New Lb3AutoSvrLib.MyMath
        txtOp3.Text = obj.Add(txtOp1.Text, txtOp2.Text)

        For i = 1 To ITERATIONS
            obj.Add(txtOp1.Text, txtOp2.Text)
        Next

        txtTime2.Text = (DateTime.Now - Start).TotalMilliseconds
    End Sub

    Private Sub Fun_Btn_Click(sender As Object, e As EventArgs) Handles Fun_Btn.Click
        Dim obj As Lb3AutoSvrLib.MyMath
        obj = New Lb3AutoSvrLib.MyMath

        F61_Lbl.Text = obj.Fun61(110, 227)
        F62_Lbl.Text = obj.Fun62(18, 19, 24)
        F63_Lbl.Text = obj.Fun63(2.35)
    End Sub
End Class
