# راقب ملف mine.cpp وأعد تجميعه وتشغيله عند كل تغيير
$source = "mine.cpp"
$exe = "make_greetings.exe"

Write-Host "Starting watcher for $source"

$fsw = New-Object System.IO.FileSystemWatcher -ArgumentList (Get-Item .).FullName, $source
$fsw.EnableRaisingEvents = $true
$action = {
    Start-Sleep -Milliseconds 200
    Write-Host "Detected change in $($Event.SourceEventArgs.Name). Rebuilding..."
    & g++ $source -o $exe 2>&1 | Write-Host
    if (Test-Path $exe) {
        Write-Host "Running generator..."
        & .\$exe 2>&1 | Write-Host
        Write-Host "Done. mine.js updated."
    } else {
        Write-Host "Build failed; see errors above."
    }
}

Register-ObjectEvent $fsw Changed -Action $action | Out-Null

Write-Host "Watcher is running. Press Enter to stop."
[Console]::ReadLine() | Out-Null

Unregister-Event -SourceIdentifier * | Out-Null
$fsw.Dispose()
Write-Host "Watcher stopped."