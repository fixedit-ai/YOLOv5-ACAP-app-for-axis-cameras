# YOLOv5 ACAP app for Axis cameras

This is a fork of the [Axis official example for object detection with YOLOv5](https://github.com/AxisCommunications/acap-native-sdk-examples/tree/main/object-detection-yolov5).

The general idea with this fork is to make the application a bit more practical. We try to keep the changes as small and local as possible to make sure that it's easy to fetch new updates from the Axis repository.

![Screenshot of the YOLOv5 app running on an Axis camera edge](./.images/screenshot-yolov5-in-axis-camera-edge.png)

## Disclaimer

This application is mostly as-is from the Axis repository. These examples are not created to be robust production applications. They do not contain unit tests, memory leak sanitization, or other safety features that we are always adding to our production applications. We are performing sporadic memory leak sanitization and are upstreaming fixes to the Axis repository when we find issues. This is a free application for you to use, use it at your own risk.

## Changes

### Visualize class labels

The official Axis example does not visualize the class labels, it simply draws the bounding boxes in the same color for all classes. This makes debugging difficult. The reason they do not draw the class label is that the `bbox` API in the SDK does not support drawing text. In this project, we have added functionality to visualize the class labels using a simple 14-segment font.

![14-segment font used for class labels](./.images/chars.png)

### Better compatibility

We build the application with the lowest supported SDK version and manifest schema. This ensures that the application is compatible with more cameras without needing to update to the latest AXIS OS. The version we use to build the application will change whenever Axis introduces dependencies on newer features in their upstream version.

### Signed binary releases

You can download a prebuilt signed version of the application from the [releases page](https://github.com/fixedit-ai/YOLOv5-ACAP-app-for-axis-cameras/releases). This version is built with the official deep learning model (COCO dataset) and is good for testing. Currently, we are only making releases for the ARTPEC-9 DLPU.

## License

The original code is licensed by Axis Communications AB.

**[Apache License 2.0](./LICENSE)**

Extensions done in this repository are licensed by FixedIT Consulting AB (and potential contributors) under the same [Apache License 2.0](./LICENSE).
