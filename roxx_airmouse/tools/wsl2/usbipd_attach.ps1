# Run in Administrator PowerShell on Windows to attach USB sensors into WSL2
param(
  [string]$OakdBusId = "1-2",
  [string]$LidarBusId = "1-3",
  [string]$FcuBusId = "1-4"
)
Write-Host "Listing USB devices via usbipd..."
usbipd list
foreach ($id in @($OakdBusId, $LidarBusId, $FcuBusId)) {
  Write-Host "Binding & attaching BusID $id to WSL2..."
  usbipd bind --busid $id 2>$null
  usbipd attach --wsl --busid $id
}
