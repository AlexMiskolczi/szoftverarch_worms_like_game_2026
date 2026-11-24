using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace Worms.Server.Data.Migrations
{
    /// <inheritdoc />
    public partial class UpdateDefaultMap : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.UpdateData(
                table: "Maps",
                keyColumn: "Id",
                keyValue: "default",
                column: "ControlPointsJson",
                value: "[{\"x\":0,\"y\":4},{\"x\":5,\"y\":8},{\"x\":10,\"y\":5},{\"x\":15,\"y\":10},{\"x\":20,\"y\":6}]");
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.UpdateData(
                table: "Maps",
                keyColumn: "Id",
                keyValue: "default",
                column: "ControlPointsJson",
                value: "[{\"x\":0,\"y\":1},{\"x\":-4,\"y\":1},{\"x\":4,\"y\":1}]");
        }
    }
}
