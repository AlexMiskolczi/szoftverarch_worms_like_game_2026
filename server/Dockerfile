FROM mcr.microsoft.com/dotnet/sdk:9.0 AS build
WORKDIR /src
COPY ["Worms.Server.csproj", "./"]
RUN dotnet restore "Worms.Server.csproj"
COPY . .
RUN dotnet publish "Worms.Server.csproj" -c Release -o /app/publish --no-restore /p:UseAppHost=false

FROM mcr.microsoft.com/dotnet/aspnet:9.0 AS final
WORKDIR /app
COPY --from=build /app/publish .
EXPOSE 8080
EXPOSE 7777/udp
ENTRYPOINT ["dotnet", "Worms.Server.dll"]
