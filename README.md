# YOLOv5 ACAP app for Axis cameras

This is a fork of the [Axis official example for object detection with YOLOv5](https://github.com/AxisCommunications/acap-native-sdk-examples/tree/main/object-detection-yolov5).

The general idea with this fork is to make the application a bit more practical. We try to keep the changes as small and local as possible to make sure that it's easy to fetch new updates from the Axis repository.

![Screenshot of the YOLOv5 app running on an Axis camera edge](./.images/screenshot-yolov5-in-axis-camera-edge.png)

## Disclaimer

This application is mostly as-is from the Axis repository. These examples are not created to be robust production applications. They do not contain unit tests, memory leak sanitization, or other safety features that we are always adding to our production applications. We are performing sporadic memory leak sanitization and are upstreaming fixes to the Axis repository when we find issues. This is a free application for you to use, use it at your own risk.

## Compatibility

This app is compatible with AXIS OS 12.11 and newer (including OS 13). Check the `.eap` file name to select the right package for your ARTPEC-8 or ARTPEC-9 camera. Other System on Chips (SoCs) are not supported.

## Download prebuild package

You can download the `.eap` application file (signed) from [the releases page](https://github.com/fixedit-ai/YOLOv5-ACAP-app-for-axis-cameras/releases).

## Changes

### Visualize class labels

The official Axis example does not visualize the class labels, it simply draws the bounding boxes in the same color for all classes. This makes debugging difficult. The reason they do not draw the class label is that the `bbox` API in the SDK does not support drawing text. In this project, we have added functionality to visualize the class labels using a simple 14-segment font.

![14-segment font used for class labels](./.images/chars.png)

### Better compatibility

We build the application with the SDK version and manifest schema that give the largest compatibility range. This ensures that the application is compatible with more cameras without needing to update to the latest AXIS OS. The version we use to build the application will change whenever Axis introduces dependencies on newer features in their upstream version.

### Signed binary releases

You can download a prebuilt signed version of the application from the [releases page](https://github.com/fixedit-ai/YOLOv5-ACAP-app-for-axis-cameras/releases). This version is built with the official deep learning model (COCO dataset) and is good for testing.

### Respawn mode

We have changed the `runmode` to `respawn` meaning that the app will always restart after a camera reboot and if the app crashes.

## Rebase strategy

We try to rebase regularly onto the latest Axis YOLOv5 example so we pick up their bug fixes and other useful updates, but we also try to keep better compatibility, and only depend on new features if they add a lot of value. Because of that, we may be selective when syncing upstream changes.

The Axis example lives in a subdirectory of the [acap-native-sdk-examples](https://github.com/AxisCommunications/acap-native-sdk-examples) monorepo. This repository is kept up-to-date using a rebase strategy like the following:

```bash
# Add the Axis repository once
git remote add axis https://github.com/AxisCommunications/acap-native-sdk-examples.git

# Fetch the latest Axis examples
git fetch axis main

# Extract the object-detection-yolov5 history into the local branch axis-yolov5
git worktree add --detach /tmp/yolov5-axis-split axis/main
git -C /tmp/yolov5-axis-split subtree split --prefix=object-detection-yolov5 HEAD -B axis-yolov5
git worktree remove /tmp/yolov5-axis-split

# First sync only: this fork started as a file copy, so connect the import
# commit to the Axis snapshot it was copied from
git replace --graft 7e4dd23 c1ba9d8 fb799d6

# Merge Axis updates and resolve conflicts, keeping compatibility and local changes
git merge axis-yolov5
```

## License

The original code is licensed by Axis Communications AB.

**[Apache License 2.0](./LICENSE)**

Extensions done in this repository are licensed by FixedIT Consulting AB (and potential contributors) under the same [Apache License 2.0](./LICENSE).
