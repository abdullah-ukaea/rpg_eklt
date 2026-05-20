#pragma once

#include <mutex>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <opencv2/core/core.hpp>

#include "patch.h"
#include "types.h"


namespace viewer
{
/**
 * @brief viewer object that displays the feature tracks as they are computed.
 */
class Viewer
{
public:
    Viewer(rclcpp::Node::SharedPtr node);
    ~Viewer();
    /**
     * @brief main running thread
     */
    void displayTracks();
    /**
     * @brief initializes the tracking data that is used to generate a preview
     */
    void initViewData(tracker::Time t);    
    /**
     * @brief Used to set the tracking data
     */
    void setViewData(tracker::Patches &patches, tracker::Time &t, 
                     tracker::ImageBuffer::iterator image_it);
private:
    /**
     * @brief function that draws on image
     */
    void drawOnImage(FeatureTrackData& data, cv::Mat& view, cv::Mat& image);
    /**
     * @brief helper function to publish image
     */
    void publishImage(cv::Mat image, tracker::Time stamp, std::string encoding, rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub);

    rclcpp::Node::SharedPtr node_;

    FeatureTrackData feature_track_data_;

    cv::Mat feature_track_view_;

    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr tracks_pub_;

    std::mutex data_mutex_;

    bool got_first_image_;
};

}
