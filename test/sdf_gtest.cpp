#include "tue/config/loaders/sdf.hpp"
#include "tue/config/reader_writer.hpp"
#include <gtest/gtest.h>

#include <ament_index_cpp/version.h>
#if AMENT_INDEX_CPP_VERSION_GTE(1, 13, 0)
#include <ament_index_cpp/get_package_share_path.hpp>
#else
#include <ament_index_cpp/get_package_share_directory.hpp>
#endif

tue::config::ReaderWriter config;

TEST(SDF, LoadSDF)
{
#if AMENT_INDEX_CPP_VERSION_GTE(1, 13, 0)
    std::string path = ament_index_cpp::get_package_share_path("tue_config").string();
#else
    std::string path = ament_index_cpp::get_package_share_directory("tue_config");
#endif
    path += "/test/model.sdf";
    EXPECT_TRUE(tue::config::loadFromSDFFile(path, config));
    EXPECT_TRUE(config.readGroup("sdf"));
}

TEST(SDF, String)
{
    std::string name;
    double nameD = 0.;
    int nameI = 0;
    config.readArray("model");
    config.nextArrayItem();
    EXPECT_FALSE(config.value("name", nameD));
    EXPECT_FALSE(config.value("name", nameI));
    EXPECT_TRUE(config.value("name", name));
    config.endArray();
    EXPECT_STREQ("robotics_testlabs_sdf/battery_table", name.c_str());
}

TEST(SDF, Double)
{
    double version = 0.;
    int versionI = 0;
    std::string versionS = "";
    EXPECT_FALSE(config.value("version", versionI));
    EXPECT_FALSE(config.value("version", versionS));
    EXPECT_TRUE(config.value("version", version));
    EXPECT_DOUBLE_EQ(1.6, version);
}

TEST(SDF, readArray)
{
    EXPECT_FALSE(config.readGroup("model"));
    EXPECT_TRUE(config.readArray("model"));
    EXPECT_TRUE(config.nextArrayItem());
    EXPECT_TRUE(config.endArray());
}

TEST(SDF, Int)
{
    config.readArray("model");
    config.nextArrayItem();
    config.readArray("link");
    config.nextArrayItem();
    int linkname = 0;
    double linknameD = 0.;
    std::string linknameS = "";
    EXPECT_TRUE(config.value("name", linknameD));
    EXPECT_FALSE(config.value("name", linknameS));
    EXPECT_TRUE(config.value("name", linkname));
    EXPECT_TRUE(config.endArray());
}

// Run all the tests that were declared with TEST()
int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
