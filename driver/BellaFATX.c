#include <ntifs.h>

DRIVER_INITIALIZE DriverEntry;
DRIVER_UNLOAD BellaUnload;
DRIVER_DISPATCH BellaDispatch;
static PDEVICE_OBJECT ControlDevice;

NTSTATUS BellaDispatch(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
    PIO_STACK_LOCATION s = IoGetCurrentIrpStackLocation(Irp);
    NTSTATUS status = STATUS_INVALID_DEVICE_REQUEST;
    UNREFERENCED_PARAMETER(DeviceObject);
    switch (s->MajorFunction) {
    case IRP_MJ_CREATE: case IRP_MJ_CLOSE: case IRP_MJ_CLEANUP:
        status = STATUS_SUCCESS; break;
    case IRP_MJ_WRITE: status = STATUS_MEDIA_WRITE_PROTECTED; break;
    case IRP_MJ_FILE_SYSTEM_CONTROL:
        status = s->MinorFunction == IRP_MN_MOUNT_VOLUME ? STATUS_UNRECOGNIZED_VOLUME : STATUS_INVALID_DEVICE_REQUEST; break;
    }
    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return status;
}

VOID BellaUnload(PDRIVER_OBJECT DriverObject)
{
    UNREFERENCED_PARAMETER(DriverObject);
    if (ControlDevice) {
        IoUnregisterFileSystem(ControlDevice);
        IoDeleteDevice(ControlDevice);
        ControlDevice = NULL;
    }
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    UNICODE_STRING name = RTL_CONSTANT_STRING(L"\\FileSystem\\BellaFATX");
    NTSTATUS status;
    ULONG i;
    UNREFERENCED_PARAMETER(RegistryPath);
    status = IoCreateDevice(DriverObject, 0, &name, FILE_DEVICE_DISK_FILE_SYSTEM, 0, FALSE, &ControlDevice);
    if (!NT_SUCCESS(status)) return status;
    for (i = 0; i <= IRP_MJ_MAXIMUM_FUNCTION; ++i) DriverObject->MajorFunction[i] = BellaDispatch;
    DriverObject->DriverUnload = BellaUnload;
    ControlDevice->Flags &= ~DO_DEVICE_INITIALIZING;
    IoRegisterFileSystem(ControlDevice);
    return STATUS_SUCCESS;
}
