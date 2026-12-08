Module Module1

    Sub Main()
        Console.WriteLine("Работа с календарём - вариант 6.")
        Dim cal As New MSACAL.Calendar()

        Dim year As Short = cal.Year
        Dim month As Short = cal.Month

        Console.WriteLine("Получение Года и месяца: {0}.{1}", year, month)

        Console.WriteLine("Замена на 2011.11")
        cal.Year = 2011
        cal.Month = 11
        Console.WriteLine("Получение Года и месяца после смены: {0}.{1}", cal.Year, cal.Month)

        cal.Year = year
        cal.Month = month
    End Sub
End Module
